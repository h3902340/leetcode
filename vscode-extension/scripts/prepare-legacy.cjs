"use strict";

const { execFileSync } = require("node:child_process");
const { existsSync, readFileSync, writeFileSync } = require("node:fs");
const { createHash } = require("node:crypto");
const { resolve, join } = require("node:path");
const { prepareLegacySolution } = require("../out/legacySource");

const root = resolve(process.argv[2] || ".");
const manifestPath = join(root, "legacy-recheck-plan.json");
const reportPath = join(root, "legacy-recheck-review.md");
const git = (...args) => execFileSync("git", args, { cwd: root, encoding: "utf8" });
const sha256 = source => createHash("sha256").update(source).digest("hex");

function prepare() {
  const commit = git("rev-parse", "HEAD").trim();
  const files = git("ls-files", "-z", "--", "*.cpp").split("\0")
    .filter(file => /^[0-9]+\.cpp$/.test(file))
    .sort((a, b) => parseInt(a) - parseInt(b));
  const changed = new Set(git("diff", "HEAD", "--name-only", "-z", "--", "*.cpp").split("\0"));
  const clean = [];
  const review = [];
  let alreadyClean = 0;
  for (const file of files) {
    if (changed.has(file)) {
      review.push({ file, reason: "File differs from the base commit." });
      continue;
    }
    const original = readFileSync(join(root, file), "utf8");
    const result = prepareLegacySolution(original);
    switch (result.status) {
      case "ready": {
        const source = result.source.trimEnd() + "\n";
        clean.push({ file, id: file.slice(0, -4), sha256: sha256(source), source });
        break;
      }
      case "already-clean":
        alreadyClean++;
        break;
      case "review":
        review.push({ file, reason: result.reason ?? "Requires manual review." });
        break;
    }
  }
  return { commit, files, clean, review, alreadyClean };
}

const { commit, files, clean, review, alreadyClean } = prepare();
if (process.argv.includes("--apply")) {
  if (existsSync(manifestPath) || existsSync(reportPath)) {
    throw new Error("This checkout already has a legacy recheck plan or report.");
  }
  for (const item of clean) writeFileSync(join(root, item.file), item.source);
  const candidates = clean.map(({ file, id, sha256 }) => ({ file, id, sha256 }));
  writeFileSync(manifestPath, JSON.stringify({ version: 1, base: commit, candidates }, null, 2) + "\n", { flag: "wx" });
  const report = [
    "# Legacy solution recheck",
    "",
    `Original drivers are preserved in Git at \`${commit.slice(0, 12)}\`.`,
    "",
    `Prepared ${clean.length} C++ solutions for LeetCode. ${alreadyClean} already had no local driver and were left out of the legacy queue.`,
    "",
    "## Files that need review",
    "",
    ...review.map(item => `- \`${item.file}\`: ${item.reason}`),
    "",
    "Preparation checks whether a solution can be separated from its driver. Each LeetCode verdict is recorded separately."
  ].join("\n") + "\n";
  writeFileSync(reportPath, report, { flag: "wx" });
}
console.log(JSON.stringify({ tracked: files.length, ready: clean.length, alreadyClean, review }, null, 2));
