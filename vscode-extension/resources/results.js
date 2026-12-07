"use strict";

const vscode = acquireVsCodeApi();
const byId = id => document.getElementById(id);
const elements = {
  problem: byId("problem"),
  idle: byId("idle"),
  run: byId("run"),
  verdict: byId("verdict"),
  mode: byId("mode"),
  status: byId("status"),
  metrics: byId("metrics"),
  detail: byId("run-detail"),
  cases: byId("cases"),
  tabs: byId("case-tabs"),
  content: byId("case-content")
};
const modeNames = {
  local: "Local examples",
  test: "LeetCode test run",
  submit: "LeetCode submission",
  verdict: "LeetCode verdict"
};
const caseNames = {
  passed: "Passed",
  failed: "Wrong answer",
  unchecked: "Unchecked",
  error: "Error"
};
const buttons = [...document.querySelectorAll("[data-action]")];
let revision;
let currentCases = [];
let selectedCase = 0;

function node(tag, text, className) {
  const element = document.createElement(tag);
  if (text !== undefined) element.textContent = text;
  if (className) element.className = className;
  return element;
}

function field(title, value, full = false) {
  const block = node("section", undefined, full ? "field full" : "field");
  block.append(node("h2", title), node("pre", value ?? "Unavailable"));
  return block;
}

function diagnostics(title, value, full = false) {
  const details = node("details", undefined, full ? "diagnostics full" : "diagnostics");
  details.append(node("summary", title), node("pre", value));
  return details;
}

function metric(label, value) {
  if (value === undefined || value === "") return;
  const container = node("div");
  container.append(node("dt", label), node("dd", value));
  elements.metrics.append(container);
}

function caseState(status) {
  return typeof status === "string" ? status.trim().toLowerCase() : "";
}

function selectCase(index, focus) {
  selectedCase = index;
  const test = currentCases[index];
  const tabs = [...elements.tabs.children];
  tabs.forEach((tab, position) => {
    tab.setAttribute("aria-selected", String(position === index));
    tab.tabIndex = position === index ? 0 : -1;
  });
  if (focus) tabs[index].focus();
  elements.content.setAttribute("aria-labelledby", tabs[index].id);
  elements.content.replaceChildren();
  const state = caseState(test.status);
  const name = Object.hasOwn(caseNames, state) ? caseNames[state] : test.status;
  if (name) elements.content.append(node("p", name, "case-status full"));
  if (test.input !== undefined) elements.content.append(field("Input", test.input, true));
  if (test.expected !== undefined || test.actual !== undefined) {
    elements.content.append(field("Expected", test.expected), field("Actual", test.actual));
  }
  if (test.detail) elements.content.append(diagnostics("Case details", test.detail, true));
  if (test.stdout) elements.content.append(diagnostics("Program output", test.stdout, true));
  if (!elements.content.childElementCount) elements.content.append(node("p", "Case details unavailable.", "case-status full"));
  vscode.setState({ revision, selectedCase });
}

function renderCases(cases, restoredCase) {
  currentCases = cases ?? [];
  elements.cases.hidden = !currentCases.length;
  elements.tabs.replaceChildren();
  elements.content.replaceChildren();
  if (!currentCases.length) return;

  currentCases.forEach((test, index) => {
    const tab = node("button");
    tab.id = `case-${index + 1}`;
    tab.type = "button";
    const label = test.label ?? `Case ${index + 1}`;
    const state = caseState(test.status);
    const known = Object.hasOwn(caseNames, state);
    const dot = node("span", undefined, known ? `dot ${state}` : "dot");
    dot.setAttribute("aria-hidden", "true");
    tab.setAttribute("role", "tab");
    tab.setAttribute("aria-controls", elements.content.id);
    tab.setAttribute("aria-label", known ? `${label}, ${caseNames[state]}` : label);
    tab.append(dot, document.createTextNode(label));
    tab.addEventListener("click", () => selectCase(index, false));
    elements.tabs.append(tab);
  });
  const firstFailure = currentCases.findIndex(test => ["failed", "error"].includes(caseState(test.status)));
  selectCase(Number.isInteger(restoredCase) && restoredCase >= 0 && restoredCase < currentCases.length
    ? restoredCase : Math.max(firstFailure, 0), false);
}

elements.tabs.addEventListener("keydown", event => {
  const last = currentCases.length - 1;
  let next;
  switch (event.key) {
    case "ArrowLeft": next = selectedCase ? selectedCase - 1 : last; break;
    case "ArrowRight": next = selectedCase === last ? 0 : selectedCase + 1; break;
    case "Home": next = 0; break;
    case "End": next = last; break;
    default: return;
  }
  if (next < 0) return;
  event.preventDefault();
  selectCase(next, true);
});

function render(snapshot, restoredCase) {
  elements.problem.textContent = snapshot?.title ?? "LeetCode Results";
  elements.idle.hidden = Boolean(snapshot);
  elements.run.hidden = !snapshot;
  if (!snapshot) return;
  elements.mode.textContent = modeNames[snapshot.mode] ?? "LeetCode";
  elements.status.textContent = snapshot.status;
  elements.verdict.dataset.tone = snapshot.tone;
  elements.metrics.replaceChildren();
  metric("Cases", snapshot.total === undefined ? undefined :
    snapshot.passed === undefined ? String(snapshot.total) : `${snapshot.passed} / ${snapshot.total}`);
  metric("Runtime", snapshot.runtime);
  metric("Memory", snapshot.memory);
  metric("Judge ID", snapshot.judgeId);
  elements.detail.hidden = !snapshot.detail;
  elements.detail.open = Boolean(snapshot.detail && snapshot.tone === "error");
  elements.detail.querySelector("pre").textContent = snapshot.detail ?? "";
  renderCases(snapshot.cases, restoredCase);
}

for (const button of buttons) {
  button.addEventListener("click", () => vscode.postMessage({ type: "action", action: button.dataset.action }));
}

window.addEventListener("message", event => {
  const message = event.data;
  if (message?.type !== "results") return;
  const { snapshot, canAct } = message;
  for (const button of buttons) {
    const action = button.dataset.action;
    if (action === "checkVerdict") {
      button.hidden = snapshot?.tone !== "pending" || !snapshot.judgeId;
      button.disabled = Boolean(snapshot?.busy);
    } else if (action !== "showOutput") {
      button.disabled = !canAct || Boolean(snapshot?.busy);
    }
  }
  if (revision !== message.revision) {
    const saved = vscode.getState();
    revision = message.revision;
    render(snapshot, saved?.revision === revision ? saved.selectedCase : undefined);
  }
});

vscode.postMessage({ type: "ready" });
