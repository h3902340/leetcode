import * as vscode from "vscode";
import { execFile } from "node:child_process";
import { access, cp, mkdir } from "node:fs/promises";
import path from "node:path";
import { setTimeout as delay } from "node:timers/promises";
import { promisify, stripVTControlCharacters } from "node:util";
import { BrowserAuthorization } from "./browserAuth";
import { isTransientReadError, LeetCodeClient, parseSession, Problem, ProblemRef, Session, Verdict } from "./client";
import { Dashboard } from "./dashboard";
import { canRunLocally, extractExamples, runExamples } from "./examples";
import { runExistingDriver } from "./existing";
import { pushSolutionToGitHub } from "./githubPush";
import { recheckLegacySolutions } from "./legacyCommand";
import { readLegacyFailures } from "./legacyResults";
import { sourceSha256 } from "./legacyRecheck";
import { ProblemRatings } from "./problemRatings";
import { ResultsAction, ResultsSnapshot, ResultsView } from "./results";
import { statementHtml } from "./statement";
import { mappedSubmissionSource } from "./submissionSource";
import { SolutionWorkspace, submissionSource } from "./workspace";

const prefix = "lcWorkspace";
const secretKey = "leetcode.webSession";
const chromeHelperOrigin = "chrome-extension://mpadbdgnmgofbakhfemfnfhaljacniba";
const dashboardReads = new Set(["daily", "dailyCalendar", "problems", "contests", "contest", "plan", "profile", "problem"]);
type SolutionTarget = vscode.Uri | string;

interface ResultRun {
  document?: vscode.Uri;
  snapshot: ResultsSnapshot;
  submission?: { slug: string; account: string };
  source?: RemoteSource;
}

interface RemoteSource {
  document: vscode.TextDocument;
  version: number;
  submission: ReturnType<typeof mappedSubmissionSource>;
}
function settings(uri?: vscode.Uri): vscode.WorkspaceConfiguration {
  return vscode.workspace.getConfiguration(prefix, uri);
}

function slugFrom(text: string, section: string): string {
  const value = text.trim();
  if (/^[a-z0-9]+(?:-[a-z0-9]+)*$/.test(value)) return value;
  try {
    const url = new URL(value);
    const match = new RegExp(`^/${section}/([a-z0-9]+(?:-[a-z0-9]+)*)/?$`).exec(url.pathname);
    if (url.origin === "https://leetcode.com" && match) return match[1];
  } catch {}
  throw new Error(`Enter a LeetCode ${section} URL or slug.`);
}

function requireTrust(): void {
  if (!vscode.workspace.isTrusted) throw new Error("Trust this workspace in VS Code to open, run, or submit solution files.");
}

function plain(text: string): string {
  return stripVTControlCharacters(text).replace(/[\u0000-\u0008\u000b-\u001f\u007f]/g, "");
}

function characterAtByteColumn(line: string, column: number): number | undefined {
  let bytes = 0;
  let character = 0;
  for (const codePoint of line) {
    bytes += Buffer.byteLength(codePoint);
    if (column <= bytes) return character;
    character += codePoint.length;
  }
  return column === bytes + 1 ? character : undefined;
}

function textInput(value: unknown, limit = 200): string {
  return typeof value === "string" ? value.trim().slice(0, limit) : "";
}

function problemReference(data: Record<string, unknown>): Pick<ProblemRef, "slug" | "contestSlug"> {
  const slug = slugFrom(textInput(data.slug), "problems");
  const contest = textInput(data.contestSlug);
  return { slug, contestSlug: contest ? slugFrom(contest, "contest") : undefined };
}

async function openInChrome(url: string): Promise<void> {
  if (process.platform === "darwin") {
    try {
      await promisify(execFile)("/usr/bin/open", ["-a", "Google Chrome", url], { timeout: 10_000 });
    } catch {
      throw new Error("VS Code could not open Google Chrome. Check that Chrome is installed.");
    }
  } else if (!await vscode.env.openExternal(vscode.Uri.parse(url))) {
    throw new Error("VS Code could not open the Chrome helper. Set Chrome as your default browser and try again.");
  }
}

export function activate(context: vscode.ExtensionContext): void {
  const sourceFiles = new SolutionWorkspace(context);
  const chromeHelperFolder = path.join(context.globalStorageUri.fsPath, "chrome-helper");
  const browserAuth = new BrowserAuthorization(chromeHelperOrigin, openInChrome, () => {
    void vscode.window.showInformationMessage(
      "Chrome has not connected to VS Code. Load the LeetCode helper in the Chrome profile where you sign in.",
      "Set Up Chrome Sign-In"
    ).then(action => {
      if (action) {
        browserAuth.dispose();
        void vscode.commands.executeCommand(`${prefix}.setupChrome`);
      }
    });
  });
  const dashboard = new Dashboard(context.extensionUri, async (action, data) => {
    try {
      return await requestDashboard(action, data);
    } catch (error) {
      if (!dashboardReads.has(action) || !isTransientReadError(error)) throw error;
      await delay(2_000);
      return requestDashboard(action, data);
    }
  });
  const resultsView = new ResultsView(context.extensionUri, handleResultsAction);
  const runtimeDiagnostics = vscode.languages.createDiagnosticCollection("leetcode");
  const latestSources = new WeakMap<vscode.TextDocument, RemoteSource>();
  const output = vscode.window.createOutputChannel("LeetCode");
  const codeLensChanged = new vscode.EventEmitter<void>();
  const cache = new Map<string, Problem>();
  const problemRatings = new ProblemRatings();
  const dashboardSolutions = new Map<string, vscode.TextDocument>();
  const running = new Set<string>();
  let account: string | undefined = context.globalState.get("lcWorkspace.account");
  let lastJudgeId: string | undefined;
  let signInAttempt: Promise<void> | undefined;
  let displayedRun: ResultRun | undefined;

  const launcher = vscode.window.createTreeView("leetcodeWorkspace.home", {
    treeDataProvider: {
      getTreeItem: (node: vscode.TreeItem) => node,
      getChildren: () => []
    }
  });
  let openingDashboard = false;
  async function openFromActivityBar(): Promise<void> {
    if (!launcher.visible || openingDashboard) return;
    openingDashboard = true;
    // Activity Bar icons open a view container. Use the empty view as a launcher.
    try {
      await vscode.commands.executeCommand("workbench.action.closeSidebar");
    } finally {
      openingDashboard = false;
      dashboard.reveal();
    }
  }
  function activateLauncher(): void {
    void openFromActivityBar().catch(() => {
      void vscode.window.showErrorMessage("LeetCode could not close the Side Bar.");
    });
  }
  context.subscriptions.push(launcher, launcher.onDidChangeVisibility(({ visible }) => {
    if (visible) activateLauncher();
  }), codeLensChanged, dashboard, resultsView, output, browserAuth,
    vscode.window.registerWebviewViewProvider(ResultsView.viewId, resultsView));
  activateLauncher();
  context.subscriptions.push(runtimeDiagnostics, vscode.window.onDidChangeActiveTextEditor(updateEditorActions),
    vscode.workspace.onDidChangeTextDocument(({ document, contentChanges }) => {
      if (contentChanges.length) clearRuntimeDiagnostic(document);
    }),
    vscode.workspace.onDidCloseTextDocument(clearRuntimeDiagnostic),
    vscode.workspace.onDidGrantWorkspaceTrust(() => {
      codeLensChanged.fire();
      updateEditorActions(vscode.window.activeTextEditor);
    }));
  updateEditorActions(vscode.window.activeTextEditor);

  function isSolution(document: vscode.TextDocument): boolean {
    return vscode.workspace.isTrusted && document.uri.scheme === "file" && document.languageId === "cpp" &&
      Boolean(vscode.workspace.getWorkspaceFolder(document.uri)) &&
      (Boolean(sourceFiles.identify(document)) || /^[0-9]+\.cpp$/.test(path.basename(document.fileName)));
  }

  function isPublishableSolution(document: vscode.TextDocument): boolean {
    return isSolution(document) ||
      (vscode.workspace.isTrusted && document.uri.scheme === "file" && document.languageId === "c" &&
        Boolean(vscode.workspace.getWorkspaceFolder(document.uri)) && /^[0-9]+\.c$/.test(path.basename(document.fileName)));
  }

  function updateEditorActions(editor: vscode.TextEditor | undefined): void {
    void vscode.commands.executeCommand("setContext", "lcWorkspace.solutionEditor", Boolean(editor && isSolution(editor.document)));
    void vscode.commands.executeCommand("setContext", "lcWorkspace.githubSolutionEditor",
      Boolean(editor && isPublishableSolution(editor.document)));
  }

  function clearRuntimeDiagnostic(document: vscode.TextDocument): void {
    latestSources.delete(document);
    runtimeDiagnostics.delete(document.uri);
  }

  function beginResult(mode: ResultsSnapshot["mode"], status: string, document?: vscode.TextDocument, title?: string): ResultRun {
    const run: ResultRun = {
      document: document?.uri,
      snapshot: { title: title ?? (document ? path.basename(document.fileName) : "LeetCode verdict"), mode, status, tone: "pending", busy: true }
    };
    displayedRun = run;
    resultsView.setCanAct(Boolean(run.document));
    resultsView.show(run.snapshot);
    return run;
  }

  function updateResult(run: ResultRun, snapshot: Partial<ResultsSnapshot>): void {
    run.snapshot = { ...run.snapshot, ...snapshot };
    if (displayedRun === run) resultsView.show(run.snapshot);
  }

  function reportRunError(run: ResultRun, error: unknown): void {
    const canceled = error instanceof vscode.CancellationError || (error as Error)?.name === "AbortError";
    const detail = canceled ? undefined : plain(error instanceof Error ? error.message : String(error));
    if (displayedRun === run) {
      output.clear();
      output.appendLine(`${run.snapshot.title}\n${detail ?? "Canceled"}`);
    }
    updateResult(run, {
      status: canceled ? "Canceled" : "Could not complete",
      tone: canceled ? "neutral" : "error",
      busy: false,
      detail
    });
  }

  function handleResultsAction(action: ResultsAction): void {
    if (action === "showOutput") {
      output.show(true);
    } else if (action === "checkVerdict") {
      if (displayedRun?.snapshot.judgeId) {
        void vscode.commands.executeCommand(`${prefix}.checkVerdict`, displayedRun.snapshot.judgeId);
      }
    } else if (displayedRun?.document && !displayedRun.snapshot.busy) {
      void vscode.commands.executeCommand(`${prefix}.${action}`, displayedRun.document);
    }
  }

  async function session(): Promise<Session | undefined> {
    const stored = await context.secrets.get(secretKey);
    return stored ? parseSession(stored) : undefined;
  }

  async function client(auth = false): Promise<LeetCodeClient> {
    let identity = await session();
    if (auth && !identity) {
      await signIn();
      identity = await session();
      if (!identity) throw new vscode.CancellationError();
    }
    return new LeetCodeClient(identity);
  }

  async function setAccount(username?: string): Promise<void> {
    cache.clear();
    lastJudgeId = undefined;
    account = username;
    await context.globalState.update("lcWorkspace.account", username);
    dashboard.accountChanged();
  }

  async function saveSession(identity: Session): Promise<void> {
    const username = await vscode.window.withProgress(
      { location: vscode.ProgressLocation.Notification, title: "Verifying your LeetCode account" },
      () => new LeetCodeClient(identity).signedInUser()
    );
    if (!username) throw new Error("LeetCode did not recognize this session. Sign in again on leetcode.com.");
    const action = await vscode.window.showInformationMessage(
      `Connect VS Code to LeetCode as ${username}?`, { modal: true }, "Connect"
    );
    if (action !== "Connect") return;
    await context.secrets.store(secretKey, `LEETCODE_SESSION=${identity.session}; csrftoken=${identity.csrf}`);
    await setAccount(username);
    void vscode.window.showInformationMessage(`Connected to LeetCode as ${username}.`);
  }

  async function signIn(): Promise<void> {
    if (signInAttempt) return signInAttempt;
    signInAttempt = (async () => {
      if (!await access(path.join(chromeHelperFolder, "manifest.json")).then(() => true, () => false)) {
        await setupChrome();
        return;
      }
      const identity = await busy("Connect your signed-in LeetCode account from the Chrome helper",
        signal => browserAuth.request(signal));
      if (identity) await saveSession(identity);
    })();
    try {
      await signInAttempt;
    } finally {
      signInAttempt = undefined;
    }
  }

  async function setupChrome(): Promise<void> {
    await mkdir(chromeHelperFolder, { recursive: true, mode: 0o700 });
    await cp(context.asAbsolutePath("chrome-helper"), chromeHelperFolder, { recursive: true });
    const action = await vscode.window.showInformationMessage(
      "In Chrome, turn on Developer mode, choose Load unpacked, and select the copied LeetCode helper folder. Then run LeetCode: Sign In again.",
      { modal: true }, "Copy Folder and Open Chrome"
    );
    if (action) {
      await vscode.env.clipboard.writeText(chromeHelperFolder);
      await openInChrome("chrome://extensions/");
    }
  }

  async function importSession(): Promise<void> {
    const input = await vscode.window.showInputBox({
      title: "Connect your LeetCode browser session",
      prompt: "Paste LEETCODE_SESSION and csrftoken from a signed-in leetcode.com request. The session is saved in VS Code SecretStorage.",
      placeHolder: "LEETCODE_SESSION=…; csrftoken=…",
      password: true,
      ignoreFocusOut: true,
      validateInput: value => {
        try {
          const identity = parseSession(value);
          if (!identity) return "Provide both LeetCode session cookies.";
        } catch {
          return "Provide both LeetCode session cookies.";
        }
        return undefined;
      }
    });
    if (input) await saveSession(parseSession(input));
  }

  function busy<T>(title: string, task: (signal: AbortSignal) => Promise<T>): Thenable<T> {
    return vscode.window.withProgress({ location: vscode.ProgressLocation.Notification, title, cancellable: true },
      async (_progress, token) => {
        const controller = new AbortController();
        if (token.isCancellationRequested) controller.abort();
        const abort = token.onCancellationRequested(() => controller.abort());
        try {
          return await task(controller.signal);
        } catch (error) {
          if (controller.signal.aborted && (error as Error)?.name === "AbortError") throw new vscode.CancellationError();
          throw error;
        } finally {
          abort.dispose();
        }
      });
  }

  function problemKey(ref: Pick<ProblemRef, "slug" | "contestSlug">): string {
    return `${ref.contestSlug ?? "practice"}/${ref.slug}`;
  }

  async function details(ref: Pick<ProblemRef, "slug" | "contestSlug">, api?: LeetCodeClient): Promise<Problem> {
    const key = problemKey(ref);
    const previous = cache.get(key);
    if (previous) return previous;
    const problem = await (api ?? await client(Boolean(ref.contestSlug))).problem(ref);
    if (problem.content) cache.set(key, problem);
    return problem;
  }

  function solutionFor(problem: Problem): vscode.TextDocument | undefined {
    const chosen = dashboardSolutions.get(problemKey(problem));
    if (chosen && !chosen.isClosed && isSolution(chosen)) return chosen;
    if (chosen) dashboardSolutions.delete(problemKey(problem));
    const candidates = vscode.workspace.textDocuments.filter(document => {
      if (document.isClosed || !isSolution(document)) return false;
      const known = sourceFiles.identify(document);
      if (known) return problemKey(known) === problemKey(problem);
      return !problem.contestSlug && path.basename(document.fileName) === `${problem.id}.cpp`;
    });
    return candidates.length === 1 ? candidates[0] : undefined;
  }

  async function openSolution(problem: Problem): Promise<void> {
    requireTrust();
    if (!problem.cpp) throw new Error("LeetCode did not provide a C++ starter for this problem.");
    const starter = `#include <string>\n#include <vector>\nusing namespace std;\n\n${problem.cpp}`;
    const document = solutionFor(problem) ?? await sourceFiles.open(problem, starter);
    dashboardSolutions.set(problemKey(problem), document);
    const visible = vscode.window.visibleTextEditors.find(editor => editor.document === document);
    const viewColumn = visible?.viewColumn ??
      (dashboard.column === vscode.ViewColumn.One ? vscode.ViewColumn.Two : vscode.ViewColumn.One);
    const editor = await vscode.window.showTextDocument(document, { viewColumn, preview: false });
    codeLensChanged.fire();
    updateEditorActions(editor);
  }

  async function disconnect(): Promise<void> {
    await context.secrets.delete(secretKey);
    await setAccount();
  }

  async function requestDashboard(action: string, data: Record<string, unknown>): Promise<unknown> {
    switch (action) {
      case "account":
        return { username: account, defaultUsername: settings().get<string>("username") };
      case "signIn":
        return signIn();
      case "disconnect":
        return disconnect();
      case "daily":
        return (await client()).daily();
      case "dailyCalendar":
        return (await client()).dailyCalendar(textInput(data.month));
      case "problemRatings":
        return problemRatings.get(data.force === true);
      case "problems": {
        const page = typeof data.page === "number" && Number.isSafeInteger(data.page) && data.page > 0
          ? Math.min(data.page, 1000) : 1;
        const pageSize = 30;
        const { difficulty } = data;
        const result = await (await client()).browse({
          search: textInput(data.search),
          difficulty: difficulty === "EASY" || difficulty === "MEDIUM" || difficulty === "HARD" ? difficulty : undefined,
          skip: (page - 1) * pageSize,
          limit: pageSize
        });
        return { ...result, page, pageSize };
      }
      case "legacyRecheckFailures": {
        if (!vscode.workspace.isTrusted) throw new Error("Trust this workspace in VS Code to find Legacy Recheck results.");
        const directories = (vscode.workspace.workspaceFolders ?? [])
          .filter(folder => folder.uri.scheme === "file").map(folder => folder.uri.fsPath);
        const { accountFingerprint, failures } = await readLegacyFailures(directories);
        if (!failures.length) return [];
        const connectedAccount = account;
        const sameAccount = connectedAccount && accountFingerprint === sourceSha256(connectedAccount.trim().toLowerCase());
        const api = await client();
        const refs = await api.problemsById(failures.map(entry => entry.id)).catch(() => []);
        const problems = new Map(refs.map(problem => [problem.id, problem]));
        const slugs = sameAccount ? failures.flatMap(entry => {
          const slug = problems.get(entry.id)?.slug;
          return slug && entry.judgeId ? [slug] : [];
        }) : [];
        const latest = connectedAccount && slugs.length
          ? await api.latestAcceptedSubmissionIds(slugs, connectedAccount).catch(() => undefined)
          : undefined;
        return failures.flatMap(({ id, verdict, judgeId }) => {
          const problem = problems.get(id);
          const accepted = latest && account === connectedAccount && problem ? latest.get(problem.slug) : undefined;
          if (accepted && judgeId && BigInt(accepted) > BigInt(judgeId)) return [];
          return [{ ...problem, id, recheckVerdict: verdict }];
        });
      }
      case "openLegacySource": {
        requireTrust();
        const id = textInput(data.id);
        if (!/^[1-9]\d*$/.test(id)) throw new Error("Enter a valid LeetCode problem number.");
        for (const folder of vscode.workspace.workspaceFolders ?? []) {
          const uri = vscode.Uri.joinPath(folder.uri, `${id}.cpp`);
          const info = await vscode.workspace.fs.stat(uri).then(file => file, () => undefined);
          if (info && (info.type & vscode.FileType.File)) {
            await vscode.window.showTextDocument(uri, { viewColumn: vscode.ViewColumn.Beside });
            return true;
          }
        }
        throw new Error(`Could not find ${id}.cpp in the workspace.`);
      }
      case "contests":
        return (await client()).contests();
      case "contest":
        return (await client()).contest(slugFrom(textInput(data.slug), "contest"));
      case "plan":
        return (await client()).studyPlan(slugFrom(textInput(data.slug), "studyplan"));
      case "openContestSite": {
        const slug = slugFrom(textInput(data.slug), "contest");
        return vscode.env.openExternal(vscode.Uri.parse(`https://leetcode.com/contest/${slug}/`));
      }
      case "profile": {
        const username = textInput(data.username) || account || settings().get<string>("username");
        return username ? (await client()).profile(username) : null;
      }
      case "problem": {
        const problem = await details(problemReference(data));
        const { id, slug, title, difficulty, paidOnly, status, contestSlug, tags } = problem;
        return {
          id, slug, title, difficulty, paidOnly, status, contestSlug, tags,
          html: statementHtml(problem.content),
          hasCpp: Boolean(problem.cpp),
          canOpen: vscode.workspace.isTrusted && Boolean(vscode.workspace.workspaceFolders?.length),
          solutionOpen: Boolean(solutionFor(problem))
        };
      }
      case "openSolution":
        await openSolution(await details(problemReference(data)));
        return true;
      case "runLocal":
      case "runRemote":
      case "pushGitHub":
      case "submit": {
        const problem = await details(problemReference(data));
        const document = solutionFor(problem);
        if (!document) throw new Error("Open the C++ solution for this problem first.");
        if (action === "pushGitHub") return pushSolutionDocument(document);
        return vscode.commands.executeCommand(`${prefix}.${action}`, document.uri);
      }
      default:
        throw new Error("This LeetCode action is unavailable.");
    }
  }

  function selectedDocument(uri?: SolutionTarget): vscode.TextDocument | undefined {
    return uri ? vscode.workspace.textDocuments.find(candidate => candidate.uri.toString() === uri.toString())
      : vscode.window.activeTextEditor?.document;
  }

  function activeDocument(uri?: SolutionTarget): vscode.TextDocument {
    const doc = selectedDocument(uri);
    if (!doc || doc.languageId !== "cpp" || doc.isClosed) throw new Error("Open a LeetCode C++ solution first.");
    return doc;
  }

  async function pushSolutionDocument(document: vscode.TextDocument): Promise<void> {
    if (document.isClosed || !isPublishableSolution(document)) {
      throw new Error("Open a solution file in a trusted LeetCode workspace first.");
    }
    if (document.isDirty && (!await document.save() || document.isDirty)) {
      throw new Error("Save the solution before pushing it to GitHub.");
    }
    const filename = path.basename(document.fileName);
    const result = await vscode.window.withProgress(
      { location: vscode.ProgressLocation.Notification, title: `Pushing ${filename} to GitHub` },
      () => pushSolutionToGitHub(document.uri.fsPath)
    );
    const message = result.alreadyPushed ? `${filename} is already on GitHub.` : `Pushed ${filename} to GitHub.`;
    void vscode.window.showInformationMessage(message, "View on GitHub").then(action => {
      if (action === "View on GitHub") void vscode.env.openExternal(vscode.Uri.parse(result.url));
    });
  }

  async function activeProblem(doc: vscode.TextDocument): Promise<Problem> {
    const known = sourceFiles.identify(doc);
    if (known) return details(known);
    const id = /^([0-9]+)\.cpp$/.exec(path.basename(doc.fileName))?.[1];
    if (!id) throw new Error("Open the matching problem from the LeetCode sidebar to link this solution.");
    const api = await client();
    const { problems } = await api.browse({ search: id, limit: 50 });
    const problem = problems.find(problem => problem.id === id);
    if (!problem) throw new Error(`Couldn't find LeetCode problem ${id}. Open it from the LeetCode sidebar to link this solution.`);
    return details(problem, api);
  }

  function showRuntimeDiagnostic(source: RemoteSource | undefined, result: Verdict): void {
    if (!source || !result.runtimeLocation) return;
    const { document, submission, version } = source;
    if (document.isClosed || document.version !== version || latestSources.get(document) !== source) return;
    const { line, column, message } = result.runtimeLocation;
    const submittedLine = submission.code.split(/\r\n|\r|\n/)[line - 1];
    if (submittedLine === undefined) return;
    const character = column === undefined ? 0 : characterAtByteColumn(submittedLine, column);
    if (character === undefined) return;
    const offset = submission.sourceOffset(line - 1, character);
    if (offset === undefined) return;
    const position = document.positionAt(offset);
    const originalLine = document.lineAt(position.line);
    if (originalLine.isEmptyOrWhitespace) return;
    const start = column === undefined || position.character >= originalLine.text.length
      ? originalLine.firstNonWhitespaceCharacterIndex : position.character;
    const range = new vscode.Range(position.line, start, position.line, originalLine.text.length);
    const cause = plain(message).trim();
    const diagnostic = new vscode.Diagnostic(range, cause ? `Runtime Error: ${cause}` : "Runtime Error",
      vscode.DiagnosticSeverity.Error);
    diagnostic.source = "LeetCode";
    runtimeDiagnostics.set(document.uri, [diagnostic]);
  }

  function showVerdict(run: ResultRun, title: string, result: Verdict): void {
    lastJudgeId = result.id;
    const lines = [
      title, `${result.status}  ·  Judge ID ${result.id}`,
      result.passed !== undefined && result.total !== undefined ? `Cases: ${result.passed}/${result.total}` : "",
      result.runtime ? `Runtime: ${result.runtime}` : "",
      result.memory ? `Memory: ${result.memory}` : "",
      result.input ? `Input\n${result.input}` : "",
      result.expected ? `Expected\n${result.expected}` : "",
      result.output ? `Actual\n${result.output}` : "",
      result.stdout ? `Program output\n${result.stdout}` : "",
      result.detail ?? "",
      result.state === "PENDING" ? "Use LeetCode: Check Verdict to continue waiting for this ID." : ""
    ];
    output.clear();
    output.appendLine(lines.filter(Boolean).map(plain).join("\n\n"));
    const { state, status, passed, total, runtime, memory, id, detail } = result;
    const tone = state === "PENDING" ? "pending" :
      status === "Accepted" ? "success" : status === "Run completed" ? "neutral" : "error";
    const aggregate = { input: result.input, expected: result.expected, actual: result.output, stdout: result.stdout };
    const cases = result.cases?.length ? result.cases : Object.values(aggregate).some(value => value !== undefined)
      ? [{ ...aggregate, label: run.snapshot.mode === "submit" ? "Reported case" : "Run output" }] : undefined;
    updateResult(run, { title, status, tone, busy: false, passed, total, runtime, memory, judgeId: id, detail, cases });
    showRuntimeDiagnostic(run.source, result);
    if (status === "Accepted" && run.submission && run.submission.account === account) {
      dashboard.problemSolved(run.submission.slug);
    }
  }

  async function judge(mode: "submit" | "examples" | "custom", uri?: SolutionTarget): Promise<void> {
    requireTrust();
    const doc = activeDocument(uri);
    const key = doc.uri.toString();
    if (running.has(key)) throw new Error("A LeetCode request for this solution is already running.");
    clearRuntimeDiagnostic(doc);
    const run = beginResult(mode === "submit" ? "submit" : "test",
      mode === "submit" ? "Submitting to LeetCode" : "Running on LeetCode", doc);
    running.add(key);
    try {
      const submission = mappedSubmissionSource(doc.getText());
      const source = { document: doc, version: doc.version, submission };
      run.source = source;
      latestSources.set(doc, source);
      const { code } = submission;
      const problem = await activeProblem(doc);
      updateResult(run, { title: problem.title });
      const remote = await client(true);
      if (mode === "submit" && account) run.submission = { slug: problem.slug, account };
      const examples = mode === "examples" ? problem.exampleTestcaseList : undefined;
      const input = mode === "custom" ? await vscode.env.clipboard.readText() :
        examples?.join("\n") || problem.exampleInputs;
      if (mode !== "submit" && !input.trim()) throw new Error(mode === "custom"
        ? "Copy one LeetCode test input to the clipboard first." : "LeetCode did not provide example inputs for this problem.");
      const verdict = await busy(mode === "submit" ? `Submitting ${problem.title} to LeetCode` : `Running ${problem.title} on LeetCode`,
        signal => mode === "submit" ? remote.submit(problem, code, signal) : remote.run(problem, code, input, signal, examples));
      showVerdict(run, problem.title, verdict);
    } catch (error) {
      reportRunError(run, error);
      throw error;
    } finally {
      running.delete(key);
    }
  }

  function command(name: string, handler: (...args: any[]) => Promise<void>): void {
    context.subscriptions.push(vscode.commands.registerCommand(`${prefix}.${name}`, async (...args) => {
      try {
        await handler(...args);
      } catch (error) {
        if (error instanceof vscode.CancellationError) return;
        const message = plain(error instanceof Error ? error.message : String(error));
        if (message.includes("\n") && !["runLocal", "runRemote", "runCustom", "submit", "checkVerdict"].includes(name)) {
          output.clear();
          output.appendLine(message);
          output.show(true);
        }
        void vscode.window.showErrorMessage(`LeetCode: ${message.split("\n")[0]}`);
      }
    }));
  }

  command("signIn", signIn);
  command("setupChrome", setupChrome);
  command("legacyRecheck", async () => recheckLegacySolutions(() => client(true), output));
  command("legacyContinue", async () => recheckLegacySolutions(() => client(true), output, true));
  command("importSession", importSession);
  command("disconnect", disconnect);
  command("practice", async () => dashboard.navigate("practice"));
  command("daily", async () => {
    const daily = await busy("Loading the Daily Challenge", async () => (await client()).daily());
    dashboard.navigate("problem", daily);
  });
  command("search", async () => dashboard.navigate("problems"));
  command("plans", async () => dashboard.navigate("plans"));
  command("contests", async () => dashboard.navigate("contests"));
  command("profile", async () => dashboard.navigate("profile"));
  command("statement", async (uri?: SolutionTarget) => {
    const doc = activeDocument(uri);
    const problem = await busy("Loading problem statement", () => activeProblem(doc));
    dashboardSolutions.set(problemKey(problem), doc);
    const sourceColumn = vscode.window.visibleTextEditors.find(editor => editor.document === doc)?.viewColumn;
    const target = !sourceColumn || (dashboard.column && dashboard.column !== sourceColumn)
      ? undefined : sourceColumn === vscode.ViewColumn.Two ? vscode.ViewColumn.One : vscode.ViewColumn.Beside;
    dashboard.navigate("problem", { id: problem.id, title: problem.title, slug: problem.slug, contestSlug: problem.contestSlug }, target);
  });
  command("copy", async (uri?: vscode.Uri) => {
    requireTrust();
    await vscode.env.clipboard.writeText(submissionSource(activeDocument(uri).getText()));
    void vscode.window.showInformationMessage("Copied submission code.");
  });
  command("submit", (uri?: SolutionTarget) => judge("submit", uri));
  command("pushGitHub", async (uri?: SolutionTarget) => {
    const document = selectedDocument(uri);
    if (!document) throw new Error("Open a LeetCode solution file first.");
    await pushSolutionDocument(document);
  });
  command("runRemote", (uri?: SolutionTarget) => judge("examples", uri));
  command("runCustom", (uri?: SolutionTarget) => judge("custom", uri));
  command("checkVerdict", async (judgeId?: string) => {
    const previous = displayedRun;
    const id = (judgeId ?? await vscode.window.showInputBox({ title: "LeetCode Judge ID", value: lastJudgeId }))?.trim();
    if (!id) return;
    const known = previous?.snapshot.judgeId === id ? previous : undefined;
    const document = vscode.workspace.textDocuments.find(doc => doc.uri.toString() === known?.document?.toString());
    const run = beginResult(known?.snapshot.mode ?? "verdict", "Checking LeetCode verdict", document,
      known?.snapshot.title ?? "LeetCode verdict");
    run.submission = known?.submission;
    run.source = known?.source;
    try {
      const api = await client(true);
      const verdict = await busy("Checking LeetCode verdict", signal => api.checkVerdict(id, signal));
      showVerdict(run, run.snapshot.title, verdict);
    } catch (error) {
      reportRunError(run, error);
      throw error;
    }
  });
  command("runLocal", async (uri?: SolutionTarget) => {
    requireTrust();
    const doc = activeDocument(uri);
    const run = beginResult("local", "Running examples locally", doc);
    const root = vscode.workspace.getWorkspaceFolder(doc.uri)?.uri.fsPath;
    try {
      const problem = await activeProblem(doc);
      updateResult(run, { title: problem.title });
      if (!canRunLocally(problem.metadata)) {
        const detail = "This problem uses a special judge interface. Choose Run on LeetCode to test the examples.";
        output.clear();
        output.appendLine(`${plain(problem.title)}\n${detail}`);
        updateResult(run, {
          status: "LeetCode judge required", tone: "neutral", busy: false,
          detail
        });
        return;
      }
      const examples = extractExamples(problem.content, problem.exampleTestcaseList ?? problem.exampleInputs, problem.metadata);
      if (!examples.length) throw new Error("LeetCode did not provide local example inputs.");
      const compiler = settings(doc.uri).get("compiler", "clang++");
      const results = await busy(`Running examples for ${problem.title}`, signal => runExamples({
        source: submissionSource(doc.getText()), metadata: problem.metadata, examples, compiler, signal,
        headerPath: context.asAbsolutePath("resources/runner.hpp"), includeDirectory: root
      }));
      const passed = results.filter(result => result.status === "passed").length;
      const failed = results.some(result => result.status === "failed" || result.status === "error");
      const status = failed ? "Example failed" : passed === results.length ? "Examples passed" : "Examples completed";
      const labels = { passed: "Passed", failed: "Failed", error: "Error", unchecked: "Unchecked" };
      updateResult(run, {
        status, tone: failed ? "error" : passed === results.length ? "success" : "neutral",
        busy: false, passed, total: results.length,
        cases: results.map((result, index) => ({ ...result, label: `Case ${index + 1}`, status: labels[result.status] }))
      });
      output.clear();
      output.appendLine(plain(problem.title));
      results.forEach((result, index) => {
        output.appendLine(`\nExample ${index + 1} · ${result.status.toUpperCase()}`);
        output.appendLine(`Input\n${plain(result.input)}`);
        if (result.expected !== undefined) output.appendLine(`Expected\n${plain(result.expected)}`);
        if (result.actual !== undefined) output.appendLine(`Actual\n${plain(result.actual)}`);
        if (result.detail) output.appendLine(plain(result.detail));
        if (result.stdout) output.appendLine(`Program output\n${plain(result.stdout)}`);
      });
    } catch (error) {
      reportRunError(run, error);
      throw error;
    }
  });
  command("existing", async (uri?: vscode.Uri) => {
    requireTrust();
    const doc = activeDocument(uri);
    const root = vscode.workspace.getWorkspaceFolder(doc.uri)?.uri.fsPath;
    if (!root) throw new Error("Open the folder containing the existing solution and testcases.");
    const result = await busy(`Running ${path.basename(doc.fileName)}`, signal =>
      runExistingDriver(root, doc.fileName, doc.getText(), settings(doc.uri).get("compiler", "clang++"), signal));
    output.clear();
    output.appendLine(plain(`${result.stdout}${result.stderr}`) || "The test driver finished without printing output.");
    output.show(true);
  });

  context.subscriptions.push(vscode.languages.registerCodeLensProvider({ language: "cpp", scheme: "file" }, {
    onDidChangeCodeLenses: codeLensChanged.event,
    provideCodeLenses: document => {
      if (!isSolution(document)) return [];
      const actions = [
        ["Problem", "statement"], ["Run Examples", "runLocal"],
        ["Run on LeetCode", "runRemote"], ["Submit", "submit"]
      ];
      if (/^[0-9]+\.cpp$/.test(path.basename(document.fileName)) && /\bmain\s*\(/.test(document.getText())) {
        actions.push(["Run Existing Driver", "existing"]);
      }
      return actions.map(([title, commandName]) => new vscode.CodeLens(new vscode.Range(0, 0, 0, 0), {
        title, command: `${prefix}.${commandName}`, arguments: [document.uri]
      }));
    }
  }));
}
