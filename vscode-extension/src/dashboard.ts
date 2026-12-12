import { randomBytes } from "node:crypto";
import * as vscode from "vscode";
import type { ProblemRef } from "./client";

type Route = "practice" | "profile" | "problems" | "contests" | "plans" | "problem";

interface Navigation {
  type: "navigate";
  route: Route;
  problem?: ProblemRef;
}

type DashboardRequest = (action: string, data: Record<string, unknown>) => Promise<unknown>;

export class Dashboard implements vscode.Disposable {
  private panel?: vscode.WebviewPanel;
  private ready = false;
  private navigation: Navigation = { type: "navigate", route: "practice" };

  constructor(private readonly extensionUri: vscode.Uri, private readonly request: DashboardRequest) {}

  get column(): vscode.ViewColumn | undefined {
    return this.panel?.viewColumn;
  }

  reveal(): void {
    if (this.panel) this.panel.reveal(this.panel.viewColumn);
    else this.navigate("practice");
  }

  navigate(route: Route, problem?: ProblemRef, column?: vscode.ViewColumn): void {
    this.navigation = { type: "navigate", route, problem };
    if (!this.panel) {
      this.create(column ?? vscode.ViewColumn.Active);
    } else {
      this.panel.reveal(column ?? this.panel.viewColumn);
      if (this.ready) void this.panel.webview.postMessage(this.navigation);
    }
  }

  accountChanged(): void {
    if (this.ready) void this.panel?.webview.postMessage({ type: "accountChanged" });
  }

  problemSolved(slug: string): void {
    if (this.ready) void this.panel?.webview.postMessage({ type: "problemSolved", slug });
  }

  dispose(): void {
    this.panel?.dispose();
  }

  private create(column: vscode.ViewColumn): void {
    const resources = vscode.Uri.joinPath(this.extensionUri, "resources");
    const panel = vscode.window.createWebviewPanel(
      "lcWorkspace.dashboard", "LeetCode Workspace", column,
      { enableScripts: true, retainContextWhenHidden: true, localResourceRoots: [resources] }
    );
    this.panel = panel;
    panel.iconPath = vscode.Uri.joinPath(resources, "activity.svg");
    let wasVisible = panel.visible;
    let wasFocused = vscode.window.state.focused;
    let resumeOnReady = false;
    const resume = (): void => {
      if (this.panel !== panel || !panel.visible) return;
      resumeOnReady = !this.ready;
      if (this.ready) void panel.webview.postMessage({ type: "resume" });
    };
    const viewState = panel.onDidChangeViewState(({ webviewPanel }) => {
      const becameVisible = webviewPanel.visible && !wasVisible;
      wasVisible = webviewPanel.visible;
      if (becameVisible) resume();
    });
    const windowState = vscode.window.onDidChangeWindowState(({ focused }) => {
      const regainedFocus = focused && !wasFocused;
      wasFocused = focused;
      if (regainedFocus) resume();
    });
    const inbox = panel.webview.onDidReceiveMessage((message: unknown) => {
      if (!message || typeof message !== "object" || !("type" in message)) return;
      if (message.type === "ready") {
        this.ready = true;
        void panel.webview.postMessage(this.navigation);
        if (resumeOnReady) resume();
        return;
      }
      if (message.type !== "request" || !("id" in message) || typeof message.id !== "number" ||
          !Number.isSafeInteger(message.id) || !("action" in message) || typeof message.action !== "string") return;
      const id = message.id;
      const data = "data" in message && message.data && typeof message.data === "object" && !Array.isArray(message.data)
        ? message.data as Record<string, unknown> : {};
      const reply = (response: Record<string, unknown>): Thenable<boolean> | undefined =>
        this.panel === panel ? panel.webview.postMessage({ type: "response", id, ...response }) : undefined;
      void this.request(message.action, data).then(
        result => reply({ data: result }),
        error => reply({ error: error instanceof vscode.CancellationError ? "Canceled." :
          error instanceof Error ? error.message : "The LeetCode request failed." })
      );
    });
    panel.onDidDispose(() => {
      inbox.dispose();
      viewState.dispose();
      windowState.dispose();
      if (this.panel === panel) {
        this.panel = undefined;
        this.ready = false;
      }
    });

    const asset = (filename: string) => panel.webview.asWebviewUri(vscode.Uri.joinPath(resources, filename));
    const nonce = randomBytes(24).toString("base64");
    panel.webview.html = `<!doctype html>
<html lang="en">
<head>
  <meta charset="utf-8">
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <meta http-equiv="Content-Security-Policy" content="default-src 'none'; img-src https://assets.leetcode.com https://leetcode.com https://s3-lc-upload.s3.amazonaws.com; style-src ${panel.webview.cspSource}; script-src 'nonce-${nonce}'; base-uri 'none'; form-action 'none';">
  <link rel="stylesheet" href="${asset("workspace.css")}">
  <link rel="stylesheet" href="${asset("workspace-profile.css")}">
  <script defer nonce="${nonce}" src="${asset("workspace-profile.js")}"></script>
  <script defer nonce="${nonce}" src="${asset("workspace.js")}"></script>
  <title>LeetCode Workspace</title>
</head>
<body><main id="app"></main></body>
</html>`;
  }
}
