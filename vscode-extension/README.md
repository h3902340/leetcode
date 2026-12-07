# LeetCode Workspace

Open your C++ practice folder in desktop VS Code and select **LeetCode** in the Activity Bar. **Practice** and **Profile** open the same LeetCode Workspace tab.

- **Practice** brings together the Daily Challenge, a searchable and filterable problem set, contests, and study plans. Selecting a problem previews its statement in the same tab.
- **Profile** shows your solved counts, recent accepted problems, contest rating, and rating history. You can also look up a public LeetCode username.

## Connect your account

1. Run **LeetCode: Set Up Chrome Sign-In** and choose **Copy Folder and Open Chrome**. In Chrome, turn on **Developer mode**, choose **Load unpacked**, and select the copied folder. On macOS, press **⌘⇧G** in the folder picker and paste the folder path. This setup is only needed once per Chrome profile.
2. Sign in at [leetcode.com](https://leetcode.com/accounts/login/) in that usual Chrome profile. Run **LeetCode: Sign In** in VS Code, then use **Connect to VS Code** in the Chrome helper tab.
3. Confirm the account shown in VS Code. The extension keeps the verified session in VS Code SecretStorage across restarts. Run **Sign In** again if the session expires. **Disconnect LeetCode Session** clears the saved session from VS Code.

The Chrome helper transfers only the two LeetCode session cookies after you click **Connect to VS Code**. The transfer stays on this computer and is available only while VS Code is waiting for that sign-in.

If Chrome is unavailable, **LeetCode: Import Browser Session** is the manual fallback. From a signed-in request to `leetcode.com` in your browser’s Network panel, paste its **Cookie** request header into the masked prompt. VS Code retains the two LeetCode session values in SecretStorage and sends them only to `leetcode.com`.

Problem browsing and public profile statistics work without a connected session. LeetCode judges your code under your connected account.

## Solve in VS Code

- In a problem preview, click **Open C++ Solution** to open the editor beside the workspace tab. Practice files use `<problem-number>.cpp` and reuse existing files. Contest files use `contests/<contest-slug>/<problem-slug>.cpp`.
- Use the buttons above your solution, in the editor toolbar, or in the problem statement. **Run Examples** compiles your current editor buffer with C++23 and runs the provided examples. Install `clang++` or set `lcWorkspace.compiler` to another C++23 compiler. For problem types that need LeetCode's own judge, use **Run on LeetCode**. Unchecked local results have no usable expected output.
- **Run on LeetCode** runs the examples on LeetCode's judge. For custom input, copy the test input in LeetCode's usual line format and run **LeetCode: Run Clipboard Test Input on LeetCode**.
- **Submit Solution** sends the current C++ editor buffer to the corresponding judge. The **LeetCode Results** panel shows the verdict, case details, expected and actual output, and any judge diagnostics. For submissions, the panel shows total test counts and any specific failing case LeetCode reveals. If a verdict is pending, **Check Verdict** continues polling the existing judge ID. Use **Show Output** to see the text log.
- For older files, **LeetCode: Run Existing C++ Test Driver** runs the original `main()` against your existing `testcases` files. It builds `Jutil.cpp` when the solution includes `Jutil.h`. Those local pieces are removed from submission code, while your solution and helper code are preserved. For manual control, surround submission code with `// leetcode:begin` and `// leetcode:end` on their own lines.

For live contests, register on the official contest page and then open **Contests** in **Practice**. The extension keeps contest submissions tied to that contest. Follow [LeetCode's contest rules](https://leetcode.com/discuss/post/951105/) when using VS Code and disable AI assistance for contest work.

The extension uses LeetCode's website endpoints. Server changes, session expiry, and access checks can interrupt remote actions. **LeetCode: Copy Submission Code** is available if you need to submit from the website.

## Build

From this directory, run `npm ci` and `npm run build`. To package it locally, run `npx @vscode/vsce package`. Install the resulting VSIX using **Extensions: Install from VSIX…** in VS Code.
