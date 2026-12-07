"use strict";

const signInOrigin = "https://leetcode.com/";
const status = document.querySelector("#status");
const connect = document.querySelector("#connect");

async function start() {
  const parameters = new URLSearchParams(location.hash.slice(1));
  const [port] = parameters.getAll("port");
  const [nonce] = parameters.getAll("nonce");
  history.replaceState(null, "", location.pathname);
  if (parameters.getAll("port").length !== 1 || parameters.getAll("nonce").length !== 1 ||
      !/^[1-9][0-9]{0,4}$/.test(port) || Number(port) > 65535 || !/^[a-f0-9]{64}$/.test(nonce)) {
    status.textContent = "Start a new connection from LeetCode: Sign In in VS Code.";
    return;
  }

  const base = `http://127.0.0.1:${port}/leetcode`;
  const request = (path, options = {}) => fetch(base + path, {
    ...options,
    headers: { "X-LeetCode-Nonce": nonce, ...options.headers },
    credentials: "omit",
    redirect: "error",
    cache: "no-store",
    referrerPolicy: "no-referrer",
    signal: AbortSignal.timeout(10_000)
  });

  try {
    const response = await request("/hello");
    if (!response.ok) throw new Error();
  } catch {
    status.textContent = "The VS Code connection isn’t open. Run LeetCode: Sign In again.";
    return;
  }

  status.textContent = "Already signed in? Connect to VS Code.";
  connect.disabled = false;
  connect.addEventListener("click", async () => {
    connect.disabled = true;
    status.textContent = "Connecting to VS Code…";
    let connected = false;
    try {
      const [session, csrf] = await Promise.all([
        chrome.cookies.get({ url: signInOrigin, name: "LEETCODE_SESSION" }),
        chrome.cookies.get({ url: signInOrigin, name: "csrftoken" })
      ]);
      if (!session?.value || !csrf?.value) {
        status.textContent = "Sign in on LeetCode, then return to this tab and try again.";
        return;
      }

      const response = await request("/session", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ session: session.value, csrf: csrf.value })
      });
      if (!response.ok) throw new Error();
      connected = true;
      status.textContent = "Return to VS Code to confirm your LeetCode account.";
    } catch {
      status.textContent = "Couldn’t connect. Check that VS Code is still waiting, then try again.";
    } finally {
      connect.disabled = connected;
    }
  });
}

void start();
