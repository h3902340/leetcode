import { execFile } from "node:child_process";
import { randomBytes } from "node:crypto";
import { access, lstat, realpath } from "node:fs/promises";
import { basename, dirname, isAbsolute, relative, resolve, sep } from "node:path";
import { promisify } from "node:util";

const execute = promisify(execFile);
const objectId = /^(?:[a-f\d]{40}|[a-f\d]{64})$/;

class GitFailure extends Error {
  constructor(readonly code: unknown, readonly diagnostic: string) {
    super("Git command failed.");
  }
}

function gitMessage(error: unknown, fallback: string): Error {
  if (!(error instanceof GitFailure)) return new Error(fallback);
  if (error.code === "ENOENT") return new Error("Git is unavailable. Install Git or add it to VS Code's PATH.");
  const detail = error.diagnostic;
  if (/authentication failed|could not read (username|password)|permission denied \(publickey\)|repository not found|403|401/i.test(detail)) {
    return new Error("GitHub denied access. Check the remote and authenticate Git in your terminal before retrying.");
  }
  if (/author identity unknown|unable to auto-detect email/i.test(detail)) {
    return new Error("Configure Git's user.name and user.email before committing.");
  }
  if (/non-fast-forward|fetch first|stale info/i.test(detail)) {
    return new Error("The GitHub branch changed. Reconcile your local branch with GitHub before retrying.");
  }
  if (/index\.lock|unable to create.*\.lock/i.test(detail)) {
    return new Error("Another Git operation is using this repository. Let it finish before retrying.");
  }
  return new Error(fallback);
}

async function git(directory: string, args: string[], environment?: NodeJS.ProcessEnv): Promise<string> {
  // check-ignore consumes pathnames directly and rejects Git's literal pathspec mode.
  const literalPathspecs = args[0] === "check-ignore" ? [] : ["--literal-pathspecs"];
  try {
    const { stdout } = await execute("git", ["-C", directory, ...literalPathspecs, ...args], {
      encoding: "utf8",
      timeout: 60_000,
      maxBuffer: 4 * 1024 * 1024,
      env: { ...process.env, GIT_TERMINAL_PROMPT: "0", ...environment }
    });
    return stdout;
  } catch (error) {
    const failure = error as { code?: unknown; stderr?: unknown };
    throw new GitFailure(failure.code, typeof failure.stderr === "string" ? failure.stderr : "");
  }
}

async function command(directory: string, args: string[], fallback: string, environment?: NodeJS.ProcessEnv): Promise<string> {
  try {
    return await git(directory, args, environment);
  } catch (error) {
    throw gitMessage(error, fallback);
  }
}

async function gitFlag(directory: string, args: string[], fallback: string): Promise<boolean> {
  try {
    await git(directory, args);
    return true;
  } catch (error) {
    if (error instanceof GitFailure && error.code === 1) return false;
    throw gitMessage(error, fallback);
  }
}

function lines(stdout: string): string[] {
  return stdout.replace(/\r?\n$/, "").split(/\r?\n/).filter(Boolean);
}

async function config(directory: string, key: string): Promise<string[]> {
  try {
    return lines(await git(directory, ["config", "--get-all", key]));
  } catch (error) {
    if (error instanceof GitFailure && error.code === 1) return [];
    throw gitMessage(error, "Git could not read this branch's upstream configuration.");
  }
}

function githubWebUrl(remoteUrl: string): string {
  const scp = /^git@github\.com:([^\s]+)$/i.exec(remoteUrl);
  let pathname: string;
  if (scp) {
    pathname = scp[1];
  } else {
    let url: URL;
    try { url = new URL(remoteUrl); }
    catch { throw new Error("The push remote must point to a github.com repository."); }
    const normalHost = url.hostname === "github.com";
    const https = url.protocol === "https:" && normalHost && !url.port;
    const ssh = url.protocol === "ssh:" && url.username === "git" && !url.password &&
      ((normalHost && (!url.port || url.port === "22")) || (url.hostname === "ssh.github.com" && url.port === "443"));
    if (!(https || ssh) || url.search || url.hash) {
      throw new Error("The push remote must point to a github.com repository.");
    }
    pathname = url.pathname.replace(/^\//, "");
  }
  const repo = /^([a-z\d-]+)\/([a-z\d_.-]+?)(?:\.git)?\/?$/i.exec(pathname);
  if (!repo || repo[2] === "." || repo[2] === "..") throw new Error("The GitHub push remote does not identify a repository.");
  return `https://github.com/${repo[1]}/${repo[2]}`;
}

async function remoteTip(root: string, remote: string, pushUrl: string, ref: string): Promise<string> {
  const fetchUrls = lines(await command(root, ["remote", "get-url", "--all", "--", remote],
    "Git could not resolve the configured remote."));
  let probe = remote;
  let environment: NodeJS.ProcessEnv | undefined;
  if (fetchUrls.length !== 1 || fetchUrls[0] !== pushUrl) {
    // Probe the push repository itself when the fetch and push destinations differ.
    // A temporary Git setting avoids adding a remote or including a URL in our argv.
    probe = `leetcode-verify-${randomBytes(6).toString("hex")}`;
    const setting = Number(process.env.GIT_CONFIG_COUNT || "0");
    if (!Number.isSafeInteger(setting) || setting < 0) throw new Error("Git could not inspect the configured push remote.");
    environment = {
      GIT_CONFIG_COUNT: String(setting + 1),
      [`GIT_CONFIG_KEY_${setting}`]: `remote.${probe}.url`,
      [`GIT_CONFIG_VALUE_${setting}`]: pushUrl
    };
    const verified = lines(await command(root, ["remote", "get-url", "--", probe],
      "Git could not inspect the configured push remote.", environment));
    if (verified.length !== 1 || verified[0] !== pushUrl) {
      throw new Error("Git's URL rules prevent checking the configured push destination.");
    }
  }
  let output: string;
  try {
    output = await git(root, ["ls-remote", "--exit-code", "--refs", "--", probe, ref], environment);
  } catch (error) {
    if (error instanceof GitFailure && error.code === 2) {
      throw new Error("That branch does not exist on GitHub. Publish or configure its upstream in Git before using this action.");
    }
    throw gitMessage(error, "Git could not check the destination branch on GitHub.");
  }
  const entry = lines(output);
  const [tip, listedRef] = entry[0]?.split("\t") ?? [];
  if (entry.length !== 1 || !objectId.test(tip ?? "") || listedRef !== ref) {
    throw new Error("GitHub did not return a unique destination branch.");
  }
  return tip;
}

async function assertOnlySolution(root: string, base: string, head: string, file: string): Promise<void> {
  const canFastForward = await gitFlag(root, ["merge-base", "--is-ancestor", base, head],
    "GitHub's latest commit is not available locally. Fetch and reconcile the branch before retrying.");
  if (!canFastForward) throw new Error("The local branch is behind or has diverged from GitHub. Reconcile it before retrying.");
  const outgoing = lines(await command(root, ["rev-list", "--parents", `${base}..${head}`],
    "Git could not inspect commits waiting to be pushed."));
  for (const line of outgoing) {
    const [commit, parent, ...otherParents] = line.split(" ");
    if (!parent || otherParents.length) throw new Error("An outgoing merge or root commit must be pushed separately.");
    const changed = (await command(root, ["diff-tree", "--no-commit-id", "--name-only", "--no-renames", "-r", "-z", parent, commit],
      "Git could not inspect commits waiting to be pushed.")).split("\0").filter(Boolean);
    if (changed.length !== 1 || changed[0] !== file) {
      throw new Error("The local branch has an outgoing commit that includes other changes. Push those commits separately first.");
    }
  }
}

export async function pushSolutionToGitHub(filePath: string): Promise<{ commit: string; url: string; alreadyPushed: boolean }> {
  const regular = await lstat(filePath).then(stat => stat.isFile(), () => false);
  if (!regular) throw new Error("Save the solution as a regular file before pushing to GitHub.");

  const fullPath = await realpath(filePath);
  const reportedRoot = await command(dirname(fullPath), ["rev-parse", "--show-toplevel"],
    "The solution must be inside a Git working tree.");
  const root = await realpath(reportedRoot.replace(/\r?\n$/, ""));
  const localPath = relative(root, fullPath);
  if (!localPath || isAbsolute(localPath) || localPath === ".." || localPath.startsWith(`..${sep}`)) {
    throw new Error("The solution must be inside the Git working tree.");
  }
  const file = localPath.split(sep).join("/");

  const haltingStates = ["MERGE_HEAD", "CHERRY_PICK_HEAD", "REVERT_HEAD", "REBASE_HEAD", "rebase-merge", "rebase-apply", "sequencer"];
  const statePaths = lines(await command(root, ["rev-parse", ...haltingStates.flatMap(state => ["--git-path", state])],
    "Git could not check the repository's operation state."));
  const operationInProgress = await Promise.all(statePaths.map(path => access(resolve(root, path)).then(() => true, () => false)));
  if (operationInProgress.some(Boolean)) throw new Error("Finish the Git merge, rebase, cherry-pick, or revert before pushing a solution.");
  if (await command(root, ["ls-files", "--unmerged"], "Git could not check for unresolved conflicts.")) {
    throw new Error("Resolve the Git index conflicts before pushing a solution.");
  }

  const branch = (await command(root, ["symbolic-ref", "--quiet", "--short", "HEAD"],
    "Check out a local Git branch before pushing a solution.")).trim();
  const head = (await command(root, ["rev-parse", "--verify", "HEAD"],
    "Create or check out an initial Git commit before pushing a solution.")).trim();
  const [remotes, refs] = await Promise.all([
    config(root, `branch.${branch}.remote`), config(root, `branch.${branch}.merge`)
  ]);
  if (remotes.length !== refs.length || remotes.length > 1) {
    throw new Error("Configure a single upstream branch before pushing a solution.");
  }
  const remote = remotes[0] ?? "origin";
  const ref = refs[0] ?? `refs/heads/${branch}`;
  if (remote === "." || !ref.startsWith("refs/heads/")) {
    throw new Error("Configure a GitHub branch as this branch's upstream.");
  }
  await command(root, ["check-ref-format", ref], "The configured upstream branch name is invalid.");
  const pushUrls = lines(await command(root, ["remote", "get-url", "--push", "--all", "--", remote],
    "Configure a GitHub push remote before pushing a solution."));
  if (pushUrls.length !== 1) throw new Error("The remote must have a single push destination.");
  const pushUrl = pushUrls[0];
  const webUrl = githubWebUrl(pushUrl);
  const base = await remoteTip(root, remote, pushUrl, ref);
  await assertOnlySolution(root, base, head, file);

  const tracked = await gitFlag(root, ["ls-files", "--error-unmatch", "--", file],
    "Git could not inspect the solution's index entry.");
  if (!tracked && await gitFlag(root, ["check-ignore", "--quiet", "--", `./${file}`], "Git could not check ignore rules.")) {
    throw new Error("This solution is ignored by Git. Adjust your ignore rules before pushing it.");
  }
  const unchanged = tracked && await gitFlag(root, ["diff", "--quiet", "--no-ext-diff", head, "--", file],
    "Git could not compare the solution to the current commit.");
  let commit = head;

  if (!unchanged) {
    const liveBranch = (await command(root, ["symbolic-ref", "--quiet", "--short", "HEAD"],
      "The checked-out branch changed. Retry from the intended branch.")).trim();
    const liveHead = (await command(root, ["rev-parse", "--verify", "HEAD"],
      "Git HEAD changed. Retry from the intended branch.")).trim();
    if (liveBranch !== branch || liveHead !== head) throw new Error("Git HEAD changed. Retry from the intended branch.");
    if (!tracked) await command(root, ["add", "--intent-to-add", "--", file], "Git could not add the selected solution.");
    try {
      await command(root, ["commit", "--only", "-m", `Solve ${basename(file)}`, "--", file],
        "Git could not commit the selected solution. Check Git status and any commit hook errors before retrying.");
    } catch (error) {
      if (!tracked) {
        // Remove only our intent-to-add entry if another operation has not staged content.
        try {
          await git(root, ["diff", "--cached", "--quiet", head, "--", file]);
          await git(root, ["reset", "--quiet", head, "--", file]);
        } catch {}
      }
      throw error;
    }
    commit = (await command(root, ["rev-parse", "--verify", "HEAD"],
      "Git created a commit but could not read it. Check Git status before retrying.")).trim();
    await assertOnlySolution(root, base, commit, file);
  }

  const url = `${webUrl}/commit/${commit}`;
  if (commit === base) return { commit, url, alreadyPushed: true };
  const currentPushUrls = lines(await command(root, ["remote", "get-url", "--push", "--all", "--", remote],
    "Git could not recheck the configured push destination."));
  if (currentPushUrls.length !== 1 || currentPushUrls[0] !== pushUrl) {
    throw new Error("The configured push destination changed. Check your remote before retrying.");
  }
  try {
    await git(root, ["push", "--no-follow-tags", "--no-mirror", "--recurse-submodules=no",
      "--", remote, `${commit}:${ref}`]);
  } catch (error) {
    throw gitMessage(error, "GitHub did not confirm the push. Your solution commit is local. Retry after checking Git's connection and credentials.");
  }
  return { commit, url, alreadyPushed: false };
}
