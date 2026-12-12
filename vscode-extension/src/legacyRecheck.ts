import { createHash, randomUUID } from "node:crypto";
import { unlinkSync } from "node:fs";
import { mkdir, open, readFile, rename, rm, writeFile } from "node:fs/promises";
import { dirname } from "node:path";
import { setTimeout as delay } from "node:timers/promises";

export interface LegacyCandidate {
  id: string;
  file: string;
  sha256: string;
}

export interface LegacyRecheckVerdict {
  id: string;
  state: string;
  status: string;
  detail?: string;
  retryAfterMs?: number;
}

type EntryStatus = "queued" | "changed" | "skipped" | "in-flight" | "pending" | "completed" | "uncertain" | "blocked";

export interface LegacyRecheckEntry extends LegacyCandidate {
  status: EntryStatus;
  judgeId?: string;
  verdict?: string;
  detail?: string;
}

export interface LegacyRecheckState {
  version: 1;
  accountFingerprint: string;
  planFingerprint: string;
  lastAttemptAt?: number;
  retryAfter?: number;
  entries: LegacyRecheckEntry[];
}

export interface LegacyRecheckResult {
  state: LegacyRecheckState;
  reason: "complete" | "limit" | "canceled" | "halted" | "pending";
  attempted: number;
  detail?: string;
}

type RecordJudgeId = (id: string) => Promise<void>;

export interface LegacyRecheckOptions {
  candidates: readonly LegacyCandidate[];
  checkpointPath: string;
  account: string;
  maxAttempts: number;
  minIntervalMs?: number;
  signal?: AbortSignal;
  readSource(candidate: LegacyCandidate): Promise<string>;
  resolve(candidate: LegacyCandidate, signal?: AbortSignal): Promise<{
    // Await onJudgeId as soon as the judge accepts the request, before polling.
    submit(source: string, signal?: AbortSignal, onJudgeId?: RecordJudgeId): Promise<LegacyRecheckVerdict>;
  } | { skipReason: string } | undefined>;
  checkVerdict?(id: string, signal?: AbortSignal): Promise<LegacyRecheckVerdict>;
  onProgress?(entry: LegacyRecheckEntry): void;
}

const statuses = new Set<EntryStatus>([
  "queued", "changed", "skipped", "in-flight", "pending", "completed", "uncertain", "blocked"
]);
export const legacyRecheckIntervalMs = 60_000;

export function sourceSha256(source: string): string {
  return createHash("sha256").update(source).digest("hex");
}

function validateOptions(options: LegacyRecheckOptions): LegacyRecheckState {
  const account = options.account.trim().toLowerCase();
  const maxInterval = 2_147_483_647;
  if (!account || !options.candidates.length || !Number.isSafeInteger(options.maxAttempts) || options.maxAttempts < 1) {
    throw new Error("A verified account, a nonempty review plan and a positive submission limit are required.");
  }
  const interval = options.minIntervalMs ?? legacyRecheckIntervalMs;
  if (!Number.isSafeInteger(interval) || interval < 0 || interval > maxInterval) {
    throw new Error("The submission interval must be a supported number of milliseconds.");
  }
  const ids = new Set<string>();
  const entries = options.candidates.map(({ id, file, sha256 }): LegacyRecheckEntry => {
    if (!/^[1-9]\d*$/.test(id) || ids.has(id) || !file || !/^[a-f0-9]{64}$/.test(sha256)) {
      throw new Error("The review plan contains an invalid or duplicate problem entry.");
    }
    ids.add(id);
    return { id, file, sha256, status: "queued" };
  });
  return {
    version: 1,
    accountFingerprint: sourceSha256(account),
    planFingerprint: sourceSha256(JSON.stringify(entries)),
    entries
  };
}

async function checkpoint(file: string, state: LegacyRecheckState): Promise<void> {
  const temp = `${file}.${randomUUID()}.tmp`;
  try {
    await writeFile(temp, JSON.stringify(state, null, 2) + "\n", { flag: "wx", mode: 0o600 });
    await rename(temp, file);
  } finally {
    await rm(temp, { force: true });
  }
}

function validJudgeId(id: unknown): id is string {
  return typeof id === "string" && /^[A-Za-z0-9][A-Za-z0-9_.-]{0,127}$/.test(id);
}

async function restore(file: string, initial: LegacyRecheckState): Promise<LegacyRecheckState> {
  let contents: string;
  try {
    contents = await readFile(file, "utf8");
  } catch (error) {
    if ((error as NodeJS.ErrnoException).code !== "ENOENT") throw error;
    await checkpoint(file, initial);
    return initial;
  }

  let saved: LegacyRecheckState;
  try {
    saved = JSON.parse(contents) as LegacyRecheckState;
  } catch {
    throw new Error("The LeetCode recheck checkpoint is unreadable.");
  }
  if (!saved || saved.version !== 1 || saved.accountFingerprint !== initial.accountFingerprint ||
      saved.planFingerprint !== initial.planFingerprint) {
    throw new Error("The existing checkpoint belongs to a different LeetCode account or review plan.");
  }
  if (!Array.isArray(saved.entries) || saved.entries.length !== initial.entries.length ||
      saved.entries.some((entry, index) => {
        const expected = initial.entries[index];
        return !entry || entry.id !== expected.id || entry.file !== expected.file ||
          entry.sha256 !== expected.sha256 || !statuses.has(entry.status) ||
          (entry.judgeId !== undefined && !validJudgeId(entry.judgeId)) ||
          (entry.status === "pending" && !entry.judgeId);
      }) ||
      [saved.lastAttemptAt, saved.retryAfter].some(time => time !== undefined && !Number.isSafeInteger(time))) {
    throw new Error("The LeetCode recheck checkpoint has invalid entries.");
  }
  return saved;
}

function messageOf(error: unknown): string {
  return (error instanceof Error ? error.message : String(error)).split("\n")[0];
}

function explicitRejection(error: unknown): string | undefined {
  const message = messageOf(error);
  if (/rate.limit|too (?:fast|frequent)|HTTP 429/i.test(message)) return "LeetCode rate limited the submission.";
  if (/browser challenge|was denied by LeetCode|HTTP (?:401|403)|invalid session/i.test(message)) {
    return "LeetCode refused the submission. Verify the connected account before continuing.";
  }
  return undefined;
}

function rememberRetryAfter(state: LegacyRecheckState, error: unknown): boolean {
  const retryAfterMs = (error as { retryAfterMs?: unknown } | null)?.retryAfterMs;
  if (typeof retryAfterMs !== "number" || !Number.isSafeInteger(retryAfterMs) || retryAfterMs <= 0) return false;
  state.retryAfter = Math.max(state.retryAfter ?? 0, Date.now() + retryAfterMs);
  return true;
}

async function withLock<T>(file: string, action: () => Promise<T>): Promise<T> {
  const lockPath = `${file}.lock`;
  let lock;
  try {
    lock = await open(lockPath, "wx", 0o600);
  } catch (error) {
    if ((error as NodeJS.ErrnoException).code !== "EEXIST") throw error;
    throw new Error("This recheck already has a local lock. Close the other run before resuming. If the editor crashed, check that no run is active before removing its .lock file.");
  }
  const closeOnExit = () => {
    try { unlinkSync(lockPath); } catch {}
  };
  process.once("exit", closeOnExit);
  try {
    await lock.writeFile(`${process.pid}\n`);
    return await action();
  } finally {
    process.removeListener("exit", closeOnExit);
    try {
      await lock.close();
    } finally {
      await rm(lockPath, { force: true });
    }
  }
}

async function waitUntil(time: number, signal?: AbortSignal): Promise<void> {
  while (time > Date.now()) {
    await delay(Math.min(time - Date.now(), 60_000), undefined, { signal });
  }
}

export async function runLegacyRecheck(options: LegacyRecheckOptions): Promise<LegacyRecheckResult> {
  const initial = validateOptions(options);
  const { checkpointPath, signal } = options;
  await mkdir(dirname(checkpointPath), { recursive: true });
  return withLock(checkpointPath, async () => {
    const state = await restore(checkpointPath, initial);
    const interval = options.minIntervalMs ?? legacyRecheckIntervalMs;
    let attempted = 0;
    const stop = (reason: LegacyRecheckResult["reason"], detail?: string): LegacyRecheckResult =>
      ({ state, attempted, reason, detail });

    async function update(entry: LegacyRecheckEntry, patch: Partial<LegacyRecheckEntry>): Promise<void> {
      Object.assign(entry, patch);
      await checkpoint(checkpointPath, state);
      // Progress display failures must not change a persisted submission decision.
      try { options.onProgress?.({ ...entry }); } catch {}
    }

    async function recordVerdict(entry: LegacyRecheckEntry, verdict: LegacyRecheckVerdict): Promise<void> {
      if (!validJudgeId(verdict.id) || (entry.judgeId && entry.judgeId !== verdict.id)) {
        throw new Error("LeetCode returned an invalid or inconsistent judge ID.");
      }
      rememberRetryAfter(state, verdict);
      await update(entry, {
        judgeId: verdict.id,
        status: verdict.state === "PENDING" ? "pending" : "completed",
        verdict: verdict.status,
        detail: undefined
      });
    }

    for (const entry of state.entries) {
      if (signal?.aborted) return stop("canceled");
      if (entry.status === "in-flight") {
        await update(entry, {
          status: "uncertain",
          detail: "Interrupted before a judge ID was recorded. Verify the submission history manually."
        });
      }
      if (entry.status === "pending") {
        if (!entry.judgeId || !options.checkVerdict) return stop("pending", "A previously accepted submission still needs its verdict.");
        try {
          await waitUntil(state.retryAfter ?? 0, signal);
          const verdict = await options.checkVerdict(entry.judgeId, signal);
          await recordVerdict(entry, verdict);
          if (verdict.state === "PENDING") return stop("pending", verdict.detail ?? "LeetCode has not returned a final verdict yet.");
        } catch (error) {
          if (rememberRetryAfter(state, error)) {
            await checkpoint(checkpointPath, state);
            return stop("pending", "LeetCode rate limited the verdict check. The judge ID was preserved.");
          }
          return stop(signal?.aborted ? "canceled" : "pending", "The previous judge ID was preserved for the next check.");
        }
      }
      if (entry.status !== "queued" && entry.status !== "blocked") continue;
      if (attempted >= options.maxAttempts) return stop("limit");

      try {
        await waitUntil(Math.max((state.lastAttemptAt ?? 0) + interval, state.retryAfter ?? 0), signal);
      } catch (error) {
        return stop(signal?.aborted ? "canceled" : "halted", messageOf(error));
      }
      if (signal?.aborted) return stop("canceled");

      let source: string;
      try {
        source = await options.readSource(entry);
      } catch {
        await update(entry, { status: "changed", detail: "The reviewed source could not be read." });
        continue;
      }
      if (sourceSha256(source) !== entry.sha256) {
        await update(entry, { status: "changed", detail: "The source no longer matches the reviewed file." });
        continue;
      }

      let resolved: Awaited<ReturnType<LegacyRecheckOptions["resolve"]>>;
      try {
        if (signal?.aborted) return stop("canceled");
        resolved = await options.resolve(entry, signal);
      } catch (error) {
        if (rememberRetryAfter(state, error)) await checkpoint(checkpointPath, state);
        return stop(signal?.aborted ? "canceled" : "halted", messageOf(error));
      }
      if (signal?.aborted) return stop("canceled");
      if (!resolved || "skipReason" in resolved) {
        await update(entry, { status: "skipped", detail: resolved?.skipReason ?? "Could not resolve the practice problem." });
        continue;
      }

      state.lastAttemptAt = Date.now();
      state.retryAfter = undefined;
      await update(entry, { status: "in-flight", detail: undefined });
      if (signal?.aborted) {
        await update(entry, { status: "queued" });
        return stop("canceled");
      }

      attempted++;
      try {
        const verdict = await resolved.submit(source, signal, async id => {
          if (!validJudgeId(id) || (entry.judgeId && entry.judgeId !== id)) {
            throw new Error("LeetCode returned an invalid or inconsistent judge ID.");
          }
          await update(entry, { status: "pending", judgeId: id });
        });
        await recordVerdict(entry, verdict);
        if (verdict.state === "PENDING") return stop("pending", verdict.detail ?? "LeetCode has not returned a final verdict yet.");
      } catch (error) {
        if (entry.judgeId) {
          if (rememberRetryAfter(state, error)) {
            await checkpoint(checkpointPath, state);
            return stop("pending", "LeetCode rate limited the verdict check. The judge ID was preserved.");
          }
          return stop(signal?.aborted ? "canceled" : "pending", "The judge ID was preserved for the next check.");
        }
        const rejected = explicitRejection(error);
        if (rejected) {
          rememberRetryAfter(state, error);
          await update(entry, { status: "blocked", detail: rejected });
          return stop("halted", rejected);
        }
        const detail = "Delivery is uncertain. This submission will not be retried automatically.";
        await update(entry, { status: "uncertain", detail });
        return stop(signal?.aborted ? "canceled" : "halted", detail);
      }
    }
    return stop("complete");
  });
}
