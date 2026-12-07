import { randomBytes } from "node:crypto";
import * as vscode from "vscode";

const actions = ["runLocal", "runRemote", "submit", "showOutput", "checkVerdict"] as const;

export type ResultsAction = (typeof actions)[number];

export interface ResultsCase {
  label?: string;
  status?: string;
  input?: string;
  expected?: string;
  actual?: string;
  stdout?: string;
  detail?: string;
}

export interface ResultsSnapshot {
  title: string;
  mode: "local" | "test" | "submit" | "verdict";
  status: string;
  tone: "success" | "error" | "pending" | "neutral";
  busy?: boolean;
  passed?: number;
  total?: number;
  runtime?: string;
  memory?: string;
  judgeId?: string;
  detail?: string;
  cases?: readonly ResultsCase[];
}

export class ResultsView implements vscode.WebviewViewProvider, vscode.Disposable {
  static readonly viewId = "leetcodeWorkspace.results";

  private view?: vscode.WebviewView;
  private subscriptions: vscode.Disposable[] = [];
  private snapshot?: ResultsSnapshot;
  private canAct = false;
  private revision = 0;

  constructor(
    private readonly extensionUri: vscode.Uri,
    private readonly onAction: (action: ResultsAction) => void
  ) {}

  resolveWebviewView(view: vscode.WebviewView): void {
    this.disposeView();
    this.view = view;
    const resources = vscode.Uri.joinPath(this.extensionUri, "resources");
    view.webview.options = { enableScripts: true, localResourceRoots: [resources] };
    this.subscriptions = [
      view.webview.onDidReceiveMessage((message: unknown) => {
        if (!message || typeof message !== "object" || !("type" in message)) return;
        if (message.type === "ready") {
          this.publish();
        } else if (message.type === "action" && "action" in message &&
          actions.includes(message.action as ResultsAction)) {
          const action = message.action as ResultsAction;
          if (action === "showOutput" && !this.snapshot) return;
          if (action === "checkVerdict" && (this.snapshot?.tone !== "pending" || !this.snapshot.judgeId)) return;
          if (action !== "showOutput" && action !== "checkVerdict" &&
              (!this.canAct || this.snapshot?.busy)) return;
          this.onAction(action);
        }
      }),
      view.onDidDispose(() => { if (this.view === view) this.disposeView(); })
    ];
    view.webview.html = this.html(view.webview, resources);
  }

  setCanAct(canAct: boolean): void {
    if (this.canAct === canAct) return;
    this.canAct = canAct;
    this.publish();
  }

  show(snapshot: ResultsSnapshot): void {
    this.snapshot = snapshot;
    this.revision++;
    if (this.view) {
      if (!this.view.visible) this.view.show(true);
      this.publish();
    } else {
      void vscode.commands.executeCommand(`${ResultsView.viewId}.focus`, { preserveFocus: true });
    }
  }

  private publish(): void {
    void this.view?.webview.postMessage({
      type: "results", snapshot: this.snapshot, canAct: this.canAct, revision: this.revision
    });
  }

  private disposeView(): void {
    this.view = undefined;
    for (const item of this.subscriptions.splice(0)) item.dispose();
  }

  dispose(): void {
    this.disposeView();
  }

  private html(webview: vscode.Webview, resources: vscode.Uri): string {
    const nonce = randomBytes(24).toString("base64");
    const css = webview.asWebviewUri(vscode.Uri.joinPath(resources, "results.css"));
    const script = webview.asWebviewUri(vscode.Uri.joinPath(resources, "results.js"));
    return `<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta http-equiv="Content-Security-Policy" content="default-src 'none'; style-src ${webview.cspSource}; script-src 'nonce-${nonce}'; base-uri 'none'; form-action 'none';">
  <link rel="stylesheet" href="${css}">
  <title>LeetCode Results</title>
  <script defer nonce="${nonce}" src="${script}"></script>
</head>
<body>
  <main id="results">
    <header class="toolbar">
      <div id="problem" class="problem">LeetCode Results</div>
      <div class="actions" role="group" aria-label="Solution actions">
        <button type="button" data-action="runLocal" disabled>Run Examples</button>
        <button type="button" data-action="runRemote" class="primary" disabled>Run on LeetCode</button>
        <button type="button" data-action="submit" disabled>Submit</button>
      </div>
    </header>

    <p id="idle" class="idle">Open a LeetCode solution and run examples to inspect the results here.</p>
    <section id="run" aria-label="Run result" hidden>
      <div class="verdict" id="verdict" data-tone="neutral">
        <div class="verdict-info" role="status" aria-live="polite">
          <span id="mode" class="mode"></span>
          <h1 id="status"></h1>
        </div>
        <dl class="metrics" id="metrics"></dl>
        <div class="actions result-actions" role="group" aria-label="Result actions">
          <button type="button" data-action="checkVerdict" hidden>Check Verdict</button>
          <button type="button" data-action="showOutput">Show Output</button>
        </div>
      </div>
      <details id="run-detail" class="diagnostics" hidden>
        <summary>Diagnostics</summary><pre></pre>
      </details>
      <div id="cases" class="cases" hidden>
        <div id="case-tabs" class="tabs" role="tablist" aria-label="Test cases"></div>
        <div id="case-content" class="case-content" role="tabpanel" tabindex="0"></div>
      </div>
    </section>
  </main>
</body>
</html>`;
  }
}
