"use strict";

const { createServer } = require("node:http");
const { readFile } = require("node:fs/promises");
const { randomBytes } = require("node:crypto");
const { resolve } = require("node:path");

const checkpoint = resolve(process.argv[2] ?? "legacy-recheck-results.json");
const host = "127.0.0.1";

async function isRunning() {
  try {
    const pid = Number((await readFile(checkpoint + ".lock", "utf8")).trim());
    if (!Number.isSafeInteger(pid) || pid < 1) return false;
    process.kill(pid, 0);
    return true;
  } catch {
    return false;
  }
}

async function snapshot() {
  const { entries } = JSON.parse(await readFile(checkpoint, "utf8"));
  const result = { total: entries.length, accepted: 0, other: 0, review: 0, remaining: 0 };
  for (const entry of entries) {
    if (entry.status === "completed") {
      result[entry.verdict === "Accepted" ? "accepted" : "other"]++;
    } else if (["skipped", "changed", "uncertain"].includes(entry.status)) {
      result.review++;
    } else {
      result.remaining++;
    }
  }
  result.processed = result.total - result.remaining;
  result.state = result.remaining === 0 ? "Complete" : await isRunning() ? "Running" : "Paused";
  result.recent = entries.filter(entry => entry.status === "completed").slice(-5).reverse()
    .map(({ id, verdict }) => ({ id, verdict }));
  return result;
}

function page(nonce) {
  return `<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>LeetCode Recheck Progress</title>
<style>
:root { color-scheme: light dark; --bg: #f6f6f6; --ink: #252525; --muted: #555; --line: #d3d3d3; --track: #e6e6e6; --accent: #865300; }
@media (prefers-color-scheme: dark) {
  :root { --bg: #1e1e1e; --ink: #e9e9e9; --muted: #b2b2b2; --line: #484848; --track: #343434; --accent: #ffb74d; }
}
* { box-sizing: border-box; }
body { background: var(--bg); color: var(--ink); margin: 0; font: 14px/1.55 -apple-system, BlinkMacSystemFont, "Segoe UI", sans-serif; }
main { max-width: 48rem; margin: auto; padding: clamp(20px, 5vw, 52px); }
header, .measure { display: flex; align-items: baseline; justify-content: space-between; gap: 12px; flex-wrap: wrap; }
h1 { font-size: clamp(24px, 5vw, 34px); line-height: 1.2; margin: 0; }
h2 { font-size: 16px; margin: 22px 0 5px; }
p, dl { margin: 0; }
#state { color: var(--accent); font-weight: 650; }
.measure { margin-top: 24px; }
.measure strong { font-size: 25px; font-variant-numeric: tabular-nums; }
#percent { font-variant-numeric: tabular-nums; color: var(--muted); }
progress { appearance: none; display: block; width: 100%; height: 12px; margin: 6px 0 14px; background: var(--track); border: 0; border-radius: 6px; overflow: hidden; accent-color: var(--accent); }
progress::-webkit-progress-bar { background: var(--track); }
progress::-webkit-progress-value { background: var(--accent); }
progress::-moz-progress-bar { background: var(--accent); }
dl { display: grid; grid-template-columns: repeat(auto-fit, minmax(105px, 1fr)); gap: 12px; padding-block: 12px; border-block: 1px solid var(--line); }
dt { color: var(--muted); }
dd { margin: 2px 0 0; font-weight: 650; font-size: 20px; font-variant-numeric: tabular-nums; }
ul { padding: 0; margin: 0; list-style: none; }
li { display: flex; justify-content: space-between; gap: 12px; padding: 6px 0; border-bottom: 1px solid var(--line); }
#notice { margin-top: 12px; color: var(--muted); }
</style>
</head>
<body><main>
<header><h1>Legacy Recheck Progress</h1><span id="state" role="status">Loading</span></header>
<div class="measure"><strong id="processed">—</strong><span id="percent">—</span></div>
<progress id="progress" aria-label="Legacy solutions processed" max="1" value="0"></progress>
<dl>
<div><dt>Accepted</dt><dd id="accepted">—</dd></div>
<div><dt>Other verdicts</dt><dd id="other">—</dd></div>
<div><dt>Need review</dt><dd id="review">—</dd></div>
<div><dt>Remaining</dt><dd id="remaining">—</dd></div>
</dl>
<section id="latest" hidden><h2>Latest verdicts</h2><ul id="recent"></ul></section>
<p id="notice"></p>
</main>
<script nonce="${nonce}">
const get = id => document.getElementById(id);
const number = new Intl.NumberFormat();
let previous;
function text(id, value) {
  const node = get(id);
  if (node.textContent !== value) node.textContent = value;
}
async function refresh() {
  try {
    const response = await fetch("/status", { cache: "no-store" });
    if (!response.ok) throw new Error();
    const data = await response.json();
    const signature = JSON.stringify(data);
    if (signature !== previous) {
      previous = signature;
      text("state", data.state);
      text("processed", number.format(data.processed) + " / " + number.format(data.total) + " processed");
      text("percent", (data.total ? (data.processed / data.total * 100).toFixed(1) : "0") + "%");
      for (const key of ["accepted", "other", "review", "remaining"]) text(key, number.format(data[key]));
      get("progress").max = data.total || 1;
      get("progress").value = data.processed;
      get("latest").hidden = !data.recent.length;
      get("recent").replaceChildren(...data.recent.map(entry => {
        const li = document.createElement("li");
        const id = document.createElement("span");
        const result = document.createElement("span");
        id.textContent = "#" + entry.id;
        result.textContent = entry.verdict || "Unknown";
        li.append(id, result);
        return li;
      }));
    }
    text("notice", data.state === "Paused" ? "The review can resume from its checkpoint in VS Code." : "");
  } catch {
    previous = undefined;
    text("state", "Unavailable");
    text("notice", "Could not read the progress file. Trying again shortly.");
  } finally {
    setTimeout(refresh, 8_000);
  }
}
refresh();
</script>
</body></html>`;
}

const server = createServer(async (request, response) => {
  const address = server.address();
  response.setHeader("Cache-Control", "no-store");
  response.setHeader("X-Content-Type-Options", "nosniff");
  response.setHeader("Cross-Origin-Resource-Policy", "same-origin");
  if (request.method !== "GET" || request.headers.host !== `${host}:${address.port}`) {
    response.writeHead(403).end();
    return;
  }
  if (request.url === "/") {
    const nonce = randomBytes(24).toString("base64");
    response.setHeader("Content-Security-Policy", `default-src 'none'; style-src 'unsafe-inline'; script-src 'nonce-${nonce}'; connect-src 'self'; base-uri 'none'; form-action 'none'`);
    response.setHeader("Content-Type", "text/html; charset=utf-8");
    response.end(page(nonce));
  } else if (request.url === "/status") {
    try {
      const progress = await snapshot();
      response.setHeader("Content-Type", "application/json");
      response.end(JSON.stringify(progress));
    } catch {
      response.writeHead(503).end();
    }
  } else {
    response.writeHead(404).end();
  }
});

server.listen(0, host, () => console.log(`http://${host}:${server.address().port}/`));
