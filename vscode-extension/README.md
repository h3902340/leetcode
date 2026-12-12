# LeetCode Workspace

Download the `.vsix` from [GitHub Releases](https://github.com/h3902340/leetcode/releases). In desktop VS Code 1.96 or later, open the Command Palette, run **Extensions: Install from VSIX…**, and select the downloaded file.

Open your C++ practice folder in desktop VS Code and select **LeetCode** in the Activity Bar to open the LeetCode Workspace editor tab. Use **Practice** and **Profile** at the top of that tab.

- **Practice** brings together the Daily Challenge, its monthly **Daily Calendar**, a searchable and filterable problem set, contests, and study plans. In the calendar, a green check marks a solved challenge. Selecting a problem previews its statement in the same tab.
- **Profile** shows your solved counts, recent accepted problems, contest rating, and rating history. You can also look up a public LeetCode username.

## Connect your account

1. Run **LeetCode: Set Up Chrome Sign-In** and choose **Copy Folder and Open Chrome**. In Chrome, turn on **Developer mode**, choose **Load unpacked**, and select the copied folder. On macOS, press **⌘⇧G** in the folder picker and paste the folder path. This setup is only needed once per Chrome profile.
2. Sign in at [leetcode.com](https://leetcode.com/accounts/login/) in that usual Chrome profile. Run **LeetCode: Sign In** in VS Code, then use **Connect to VS Code** in the Chrome helper tab.
3. Confirm the account shown in VS Code. The extension keeps the verified session in VS Code SecretStorage across restarts. Run **Sign In** again if the session expires. **Disconnect LeetCode Session** clears the saved session from VS Code.

The Chrome helper transfers only the two LeetCode session cookies after you click **Connect to VS Code**. The transfer stays on this computer and is available only while VS Code is waiting for that sign-in.

If Chrome is unavailable, **LeetCode: Import Browser Session** is the manual fallback. From a signed-in request to `leetcode.com` in your browser’s Network panel, paste its **Cookie** request header into the masked prompt. VS Code retains the two LeetCode session values in SecretStorage and sends them only to `leetcode.com`.

Problem browsing and public profile statistics work without a connected session. LeetCode judges your code under your connected account.

The open workspace refreshes its LeetCode data when you return after idle or your network comes back, using the saved session.

## Solve in VS Code

- In a problem preview, click **Open C++ Solution** to open the editor beside the workspace tab. Practice files use `<problem-number>.cpp` and reuse existing files. Contest files use `contests/<contest-slug>/<problem-slug>.cpp`.
- Use the buttons above your solution, in the editor toolbar, or in the problem statement. **Run Examples** compiles your current editor buffer with C++23 and runs the provided examples. Install `clang++` or set `lcWorkspace.compiler` to another C++23 compiler. For problem types that need LeetCode's own judge, use **Run on LeetCode**. Unchecked local results have no usable expected output.
- **Run on LeetCode** runs the examples on LeetCode's judge. For custom input, copy the test input in LeetCode's usual line format and run **LeetCode: Run Clipboard Test Input on LeetCode**.
- **Submit Solution** sends the current C++ editor buffer to the corresponding judge. The **LeetCode Results** panel shows the verdict, case details, expected and actual output, and any judge diagnostics. For submissions, the panel shows total test counts and any specific failing case LeetCode reveals. If a verdict is pending, **Check Verdict** continues polling the existing judge ID. Use **Show Output** to see the text log.
- When a remote runtime error includes a location in your C++ code, VS Code underlines it and adds an entry to **Problems**. Editing the file or starting another remote run clears the marker.
- **Push to GitHub** saves the open solution, commits its file, and pushes the commit to the GitHub branch tracked by your repository. The button uses your existing Git credentials.
- For older files, **LeetCode: Run Existing C++ Test Driver** runs the original `main()` against your existing `testcases` files. It builds `Jutil.cpp` when the solution includes `Jutil.h`. Those local pieces are removed from submission code, while your solution and helper code are preserved. For manual control, surround submission code with `// leetcode:begin` and `// leetcode:end` on their own lines.

For live contests, register on the official contest page and then open **Contests** in **Practice**. The extension keeps contest submissions tied to that contest. Follow [LeetCode's contest rules](https://leetcode.com/discuss/post/951105/) when using VS Code and disable AI assistance for contest work.

The extension uses LeetCode's website endpoints. Server changes, session expiry, and access checks can interrupt remote actions. **LeetCode: Copy Submission Code** is available if you need to submit from the website.

## Recheck older solutions

In a separate Git worktree, build the extension and run `node vscode-extension/scripts/prepare-legacy.cjs <worktree> --apply`. This strips recognized local drivers and creates a `legacy-recheck-plan.json` with the reviewed file hashes. The accompanying review report lists files that need manual cleanup. The original drivers remain in Git at the baseline commit.

Open the plan and run **LeetCode: Recheck Legacy Solutions**. Each invocation submits up to three reviewed C++ solutions by default, with at least one minute between submissions. **Continue All Legacy Rechecks** processes the remaining queue at the same pace. Both retry temporary problem lookup failures up to twice, record inaccessible Premium problems as skipped, and stop on throttling, account refusal, or uncertain delivery. A saved judge ID is checked before moving on, and rerunning either command resumes the same account and plan from `legacy-recheck-results.json` after any recorded cooldown.

Choose **Failed rechecks** under **Practice → Problem Set** to see the failed verdicts from the saved checkpoint. A newer Accepted submission on the same LeetCode account clears that problem from the filter. The extension looks for the checkpoint in the open workspace or a linked Git worktree. Name, number, and difficulty filters also work on these results.

## Build

From this directory, run `npm ci` and `npm run build`. To package it locally, run `npx @vscode/vsce package`. Install the resulting VSIX using **Extensions: Install from VSIX…** in VS Code.
