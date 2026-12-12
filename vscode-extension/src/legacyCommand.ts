import * as vscode from "vscode";
import { access, readFile, realpath } from "node:fs/promises";
import { basename, dirname, join } from "node:path";
import { setTimeout as delay } from "node:timers/promises";
import { isTransientReadError, PremiumProblemUnavailableError, type LeetCodeClient } from "./client";
import { legacyRecheckIntervalMs, runLegacyRecheck, type LegacyCandidate, type LegacyRecheckResult } from "./legacyRecheck";
import { legacyResultsFilename } from "./legacyResults";

const planName = "legacy-recheck-plan.json";

async function retryProblemLookup<T>(lookup: () => Promise<T>, signal?: AbortSignal): Promise<T> {
  for (const backoffMs of [2_000, 5_000]) {
    signal?.throwIfAborted();
    try {
      return await lookup();
    } catch (error) {
      if (signal?.aborted || !isTransientReadError(error)) throw error;
    }
    await delay(backoffMs, undefined, { signal });
  }
  signal?.throwIfAborted();
  return lookup();
}

async function selectPlan(): Promise<vscode.Uri | undefined> {
  const active = vscode.window.activeTextEditor?.document.uri;
  if (active?.scheme === "file" && basename(active.fsPath) === planName) return active;
  for (const folder of vscode.workspace.workspaceFolders ?? []) {
    const path = join(folder.uri.fsPath, planName);
    if (folder.uri.scheme === "file" && await access(path).then(() => true, () => false)) {
      return vscode.Uri.file(path);
    }
  }
  return (await vscode.window.showOpenDialog({
    canSelectMany: false,
    filters: { "LeetCode recheck plan": ["json"] },
    openLabel: "Open Legacy Recheck Plan"
  }))?.[0];
}

async function readPlan(uri: vscode.Uri): Promise<{ directory: string; base: string; candidates: LegacyCandidate[] }> {
  if (uri.scheme !== "file" || basename(uri.fsPath) !== planName) {
    throw new Error(`Select the prepared ${planName} file.`);
  }
  const file = await realpath(uri.fsPath);
  const plan = JSON.parse(await readFile(file, "utf8"));
  if (!plan || plan.version !== 1 || typeof plan.base !== "string" || !/^[a-f0-9]{40}$/.test(plan.base) ||
      !Array.isArray(plan.candidates) || plan.candidates.length === 0 ||
      plan.candidates.some((item: LegacyCandidate | null) =>
        !item || typeof item.id !== "string" || !/^\d+$/.test(item.id) || item.file !== `${item.id}.cpp` ||
        typeof item.sha256 !== "string" || !/^[a-f0-9]{64}$/.test(item.sha256))) {
    throw new Error("The legacy recheck plan is invalid.");
  }
  return { directory: dirname(file), base: plan.base, candidates: plan.candidates };
}

function verdictSummary(result: LegacyRecheckResult): string {
  const completed = result.state.entries.filter(entry => entry.status === "completed");
  const accepted = completed.filter(entry => entry.verdict?.toLowerCase() === "accepted").length;
  const remaining = result.state.entries.filter(entry => ["queued", "pending", "blocked"].includes(entry.status)).length;
  const review = result.state.entries.length - completed.length - remaining;
  return `${accepted} accepted, ${completed.length - accepted} other verdicts, ${remaining} remaining, ${review} skipped or need review.`;
}

export async function recheckLegacySolutions(
  getClient: () => Promise<LeetCodeClient>, output: vscode.OutputChannel, continueAll = false
): Promise<void> {
  if (!vscode.workspace.isTrusted) throw new Error("Open the recheck plan from a trusted VS Code workspace.");
  const uri = await selectPlan();
  if (!uri) return;
  const { directory, base, candidates } = await readPlan(uri);
  const checkpointPath = join(directory, legacyResultsFilename);
  const maxAttempts = continueAll ? candidates.length
    : vscode.workspace.getConfiguration("lcWorkspace").get("legacyRecheckBatchSize", 3);
  const api = await getClient();
  const account = await api.signedInUser();
  if (!account) throw new Error("Connect your LeetCode account before running the legacy recheck.");

  output.clear();
  output.appendLine(`Legacy LeetCode recheck, baseline ${base.slice(0, 12)}`);
  output.appendLine(`Up to ${maxAttempts} practice submissions this run, at least ${legacyRecheckIntervalMs / 1000} seconds apart.`);
  output.appendLine(`Checkpoint: ${checkpointPath}\n`);
  output.show(true);
  const result = await vscode.window.withProgress({
    location: vscode.ProgressLocation.Notification,
    title: "Rechecking old LeetCode solutions",
    cancellable: true
  }, async (progress, token) => {
    const controller = new AbortController();
    if (token.isCancellationRequested) controller.abort();
    const subscription = token.onCancellationRequested(() => controller.abort());
    try {
      return await runLegacyRecheck({
        candidates,
        checkpointPath,
        account,
        maxAttempts,
        signal: controller.signal,
        async readSource(candidate) {
          const file = join(directory, candidate.file);
          if (await realpath(file) !== file || vscode.workspace.textDocuments.some(doc => doc.uri.fsPath === file && doc.isDirty)) {
            throw new Error("The reviewed file has been redirected or has unsaved changes.");
          }
          return readFile(file, "utf8");
        },
        async resolve(candidate, signal) {
          const { problems } = await retryProblemLookup(() => api.browse({ search: candidate.id, limit: 50 }, signal), signal);
          const ref = problems.find(problem => problem.id === candidate.id);
          if (!ref) return;
          const problem = await retryProblemLookup(() => api.problem(ref, signal), signal).catch((error: unknown) => {
            if (error instanceof PremiumProblemUnavailableError) return undefined;
            throw error;
          });
          if (!problem) return { skipReason: "LeetCode did not provide this Premium problem to the connected session." };
          if (problem.id !== candidate.id || !problem.cpp || problem.contestSlug) return;
          return { submit: (source, signal, onJudgeId) => api.submit(problem, source, signal, onJudgeId) };
        },
        checkVerdict: (id, signal) => api.checkVerdict(id, signal),
        onProgress(entry) {
          const label = entry.verdict ?? entry.status;
          progress.report({ message: `#${entry.id} ${label}` });
          output.appendLine(`#${entry.id} ${label}${entry.judgeId ? ` (judge ${entry.judgeId})` : ""}${entry.detail ? ` — ${entry.detail}` : ""}`);
        }
      });
    } finally {
      subscription.dispose();
    }
  });
  const summary = verdictSummary(result);
  output.appendLine(`\n${summary}`);
  if (result.detail) output.appendLine(result.detail);
  const action = await vscode.window.showInformationMessage(
    result.detail ? `${result.detail} ${summary}` : summary, "Open Recheck Results"
  );
  if (action) await vscode.window.showTextDocument(vscode.Uri.file(checkpointPath));
}
