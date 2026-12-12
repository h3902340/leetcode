import { mkdir, writeFile } from "node:fs/promises";
import { dirname } from "node:path";
import * as vscode from "vscode";

export interface ProblemLocation {
  id: string;
  slug: string;
  title: string;
  contestSlug?: string;
}

export class SolutionWorkspace {
  constructor(private readonly context: vscode.ExtensionContext) {}

  async open(problem: ProblemLocation, starter: string): Promise<vscode.TextDocument> {
    const folder = await this.getFolder();
    const uri = this.solutionUri(folder, problem);
    const key = this.key(uri);
    const previous = this.context.workspaceState.get<ProblemLocation>(key);
    if (previous && previous.slug !== problem.slug) {
      throw new Error(`${uri.fsPath} is already associated with ${previous.title}.`);
    }
    try {
      // Exclusive creation preserves existing solutions even if two commands race.
      await mkdir(dirname(uri.fsPath), { recursive: true });
      await writeFile(uri.fsPath, starter.trimEnd() + "\n", { flag: "wx" });
    } catch (error) {
      if ((error as NodeJS.ErrnoException).code !== "EEXIST") {
        throw error;
      }
    }
    const document = await vscode.workspace.openTextDocument(uri);
    await this.context.workspaceState.update(key, problem);
    return document;
  }

  identify(document: vscode.TextDocument): ProblemLocation | undefined {
    return this.context.workspaceState.get<ProblemLocation>(this.key(document.uri));
  }

  private key(uri: vscode.Uri): string {
    return `leetcode.solution.${uri.toString()}`;
  }

  private solutionUri(folder: vscode.WorkspaceFolder, problem: ProblemLocation): vscode.Uri {
    if (folder.uri.scheme !== "file") {
      throw new Error("Open a local workspace folder to write C++ solutions.");
    }
    if (problem.contestSlug) {
      const validSlug = /^[a-z0-9]+(?:-[a-z0-9]+)*$/;
      if (!validSlug.test(problem.contestSlug) || !validSlug.test(problem.slug)) {
        throw new Error("LeetCode returned an invalid contest or problem URL.");
      }
      return vscode.Uri.joinPath(folder.uri, "contests", problem.contestSlug, `${problem.slug}.cpp`);
    }
    if (!/^\d+$/.test(problem.id)) {
      throw new Error("LeetCode returned a nonnumeric problem number.");
    }
    return vscode.Uri.joinPath(folder.uri, `${problem.id}.cpp`);
  }

  private async getFolder(): Promise<vscode.WorkspaceFolder> {
    const active = vscode.window.activeTextEditor?.document.uri;
    const activeFolder = active && vscode.workspace.getWorkspaceFolder(active);
    if (activeFolder) {
      return activeFolder;
    }
    const folders = vscode.workspace.workspaceFolders ?? [];
    if (folders.length === 1) {
      return folders[0];
    }
    if (!folders.length) {
      throw new Error("Open your LeetCode practice folder before creating a solution.");
    }
    const selection = await vscode.window.showWorkspaceFolderPick({
      placeHolder: "Choose the folder for your LeetCode solution",
    });
    if (!selection) {
      throw new Error("No solution folder selected.");
    }
    return selection;
  }
}

export { submissionSource } from "./submissionSource";
