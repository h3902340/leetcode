import { execFile } from "node:child_process";
import { readFile, stat } from "node:fs/promises";
import { join } from "node:path";
import { promisify } from "node:util";
import type { LegacyRecheckEntry } from "./legacyRecheck";

export const legacyResultsFilename = "legacy-recheck-results.json";

interface LegacyFailure {
  id: string;
  verdict: string;
  judgeId?: string;
}

async function newestCheckpoint(directories: readonly string[]): Promise<string | undefined> {
  const files = await Promise.all(directories.map(async directory => {
    const file = join(directory, legacyResultsFilename);
    try {
      const info = await stat(file);
      return info.isFile() ? { file, modified: info.mtimeMs } : undefined;
    } catch (error) {
      if ((error as NodeJS.ErrnoException).code !== "ENOENT") throw error;
    }
  }));
  return files.filter(entry => entry !== undefined).sort((a, b) => b.modified - a.modified)[0]?.file;
}

async function gitWorktrees(directory: string): Promise<string[]> {
  try {
    const { stdout } = await promisify(execFile)("git", ["-C", directory, "worktree", "list", "--porcelain", "-z"], {
      timeout: 5_000, windowsHide: true
    });
    return stdout.split("\0").filter(field => field.startsWith("worktree ")).map(field => field.slice("worktree ".length));
  } catch {
    return [];
  }
}

export async function readLegacyFailures(directories: readonly string[]): Promise<{
  accountFingerprint: string | undefined;
  failures: LegacyFailure[];
}> {
  let file = await newestCheckpoint(directories);
  if (!file) {
    const worktrees = (await Promise.all(directories.map(gitWorktrees))).flat();
    file = await newestCheckpoint([...new Set(worktrees)]);
  }
  if (!file) throw new Error("No Legacy Recheck results were found in this workspace or its Git worktrees.");
  const checkpoint = JSON.parse(await readFile(file, "utf8"));
  if (checkpoint?.version !== 1 || !Array.isArray(checkpoint.entries)) {
    throw new Error("The Legacy Recheck results file is invalid.");
  }
  const accountFingerprint = typeof checkpoint.accountFingerprint === "string" && /^[a-f0-9]{64}$/.test(checkpoint.accountFingerprint)
    ? checkpoint.accountFingerprint : undefined;
  const failures = checkpoint.entries.flatMap((entry: Partial<LegacyRecheckEntry> | null) => {
    if (entry?.status !== "completed" || typeof entry.id !== "string" || !/^[1-9]\d*$/.test(entry.id) ||
        entry.file !== `${entry.id}.cpp` || typeof entry.verdict !== "string" || !entry.verdict.trim() ||
        entry.verdict.trim().toLowerCase() === "accepted") return [];
    const judgeId = typeof entry.judgeId === "string" && /^[1-9]\d{0,127}$/.test(entry.judgeId) ? entry.judgeId : undefined;
    return [{ id: entry.id, verdict: entry.verdict.trim(), judgeId }];
  });
  return { accountFingerprint, failures };
}
