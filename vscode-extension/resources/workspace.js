"use strict";

(() => {
  const vscode = acquireVsCodeApi();
  const root = document.querySelector("#app");
  const pending = new Map();
  let requestId = 0;
  const sections = [["problems", "Problem Set"], ["contests", "Contests"], ["plans", "Study Plans"]];
  const plans = [["leetcode-75", "LeetCode 75"], ["top-interview-150", "Top Interview 150"]];
  const state = {
    view: { kind: "practice" },
    section: "problems",
    search: "",
    difficulty: "",
    page: 1,
    contestFilter: "current",
    contestSearch: "",
    contestPage: 1,
    account: undefined
  };
  const dataCache = new Map();
  let headerAccount;
  let accountRevision = 0;

  function request(action, data) {
    const id = ++requestId;
    return new Promise((resolve, reject) => {
      const timeout = setTimeout(() => {
        pending.delete(id);
        reject(new Error("VS Code took too long to respond. Try again."));
      }, 360_000);
      pending.set(id, { resolve, reject, timeout });
      vscode.postMessage({ type: "request", id, action, data });
    });
  }

  function getCached(action, maxAge) {
    const now = Date.now();
    const cached = dataCache.get(action);
    if (cached && cached.until > now) return cached.promise;
    const promise = request(action).catch(error => {
      if (dataCache.get(action)?.promise === promise) dataCache.delete(action);
      throw error;
    });
    dataCache.set(action, { promise, until: now + maxAge });
    return promise;
  }

  function node(tag, className, text) {
    const item = document.createElement(tag);
    if (className) item.className = className;
    if (text !== undefined) item.textContent = text;
    return item;
  }

  function button(label, onClick, className = "button") {
    const item = node("button", className, label);
    item.type = "button";
    item.addEventListener("click", onClick);
    return item;
  }

  function heading(title, description) {
    const group = node("div", "page-heading");
    const main = node("h1", "page-title", title);
    main.tabIndex = -1;
    main.dataset.pageTitle = "";
    group.append(main);
    if (description) group.append(node("p", "page-description", description));
    return group;
  }

  function note(text, className = "status-note") {
    const item = node("p", className, text);
    item.setAttribute("role", "status");
    return item;
  }

  function reportError(container, error, retry) {
    const box = node("div", "notice error");
    box.setAttribute("role", "alert");
    box.append(node("span", "", error instanceof Error ? error.message : String(error)));
    if (retry) box.append(button("Retry", retry));
    container.replaceChildren(box);
  }

  function empty(text) {
    return node("p", "empty", text);
  }

  function navigation(name, entries, active, select) {
    const bar = node("nav", "nav-tabs");
    bar.setAttribute("aria-label", name);
    entries.forEach(([key, label]) => {
      const item = button(label, () => select(key), "tab");
      if (key === active) item.setAttribute("aria-current", "page");
      bar.append(item);
    });
    return bar;
  }

  function renderAccount() {
    if (!headerAccount?.isConnected) return;
    headerAccount.replaceChildren();
    if (!state.account) return;
    if (state.account.username) {
      const account = button(state.account.username, () => navigate({ kind: "profile" }), "account-link");
      account.setAttribute("aria-label", `Open LeetCode profile for ${state.account.username}`);
      headerAccount.append(account);
    } else {
      const signIn = button("Sign In", () => runAction(signIn, "signIn", undefined, headerAccount, loadAccount), "button");
      headerAccount.append(signIn);
    }
  }

  async function loadAccount() {
    const key = ++accountRevision;
    try {
      const account = await request("account");
      if (key !== accountRevision) return;
      const wasUnknown = state.account === undefined;
      state.account = account ?? {};
      renderAccount();
      if (state.view.kind === "profile" && wasUnknown) render();
    } catch {
      if (key !== accountRevision) return;
      state.account = {};
      renderAccount();
      if (state.view.kind === "profile") render();
    }
  }

  function navigate(view, focus = true) {
    state.view = view;
    window.scrollTo(0, 0);
    render();
    if (focus) root.querySelector("[data-page-title], .back-link")?.focus({ preventScroll: true });
  }

  function openPractice(section = state.section) {
    state.section = section;
    navigate({ kind: "practice" });
  }

  function openProblem(ref, loaded) {
    if (!ref || typeof ref.slug !== "string") return;
    const back = state.view.kind === "problem" ? state.view.back : state.view;
    navigate({ kind: "problem", ref, loaded, back });
  }

  function render() {
    const page = state.view.kind === "profile" ? "profile" : "practice";
    const top = node("header", "workspace-header");
    top.append(
      node("div", "brand", "LeetCode"),
      navigation("Workspace pages", [["practice", "Practice"], ["profile", "Profile"]], page, kind => {
        if (kind === "profile") navigate({ kind });
        else openPractice();
      })
    );
    headerAccount = node("div", "account");
    top.append(headerAccount);
    const content = node("section", "workspace-page");
    root.replaceChildren(top, content);
    renderAccount();
    if (page === "profile") {
      if (!state.account) content.append(note("Loading your account…"));
      else window.renderWorkspaceProfile?.({ mount: content, request, openProblem, account: state.account });
      return;
    }
    switch (state.view.kind) {
      case "problem": return renderProblem(content, state.view);
      case "contest": return renderContest(content, state.view);
      case "plan": return renderPlan(content, state.view);
      default: return renderPractice(content);
    }
  }

  async function loadInto(container, loading, getData, renderData) {
    const generation = (container.loadGeneration ?? 0) + 1;
    container.loadGeneration = generation;
    container.setAttribute("aria-busy", "true");
    container.replaceChildren(note(loading));
    const isCurrent = () => container.isConnected && container.loadGeneration === generation;
    try {
      const result = await getData();
      if (!isCurrent()) return;
      container.replaceChildren();
      renderData(result);
    } catch (error) {
      if (isCurrent()) reportError(container, error, () => loadInto(container, loading, getData, renderData));
    } finally {
      if (isCurrent()) container.removeAttribute("aria-busy");
    }
  }

  async function runAction(item, action, data, feedback, onDone) {
    item.disabled = true;
    try {
      await request(action, data);
      if (feedback?.isConnected && feedback.classList.contains("action-feedback")) feedback.replaceChildren();
      onDone?.();
    } catch (error) {
      if (feedback?.isConnected) {
        if (feedback.classList.contains("account")) feedback.append(note(error.message));
        else reportError(feedback, error);
      }
    } finally {
      item.disabled = false;
    }
  }

  function badge(text, variant) {
    return node("span", `badge${variant ? ` ${variant}` : ""}`, text);
  }

  function difficulty(value) {
    const known = { easy: "Easy", medium: "Medium", hard: "Hard" };
    const key = String(value ?? "").toLowerCase();
    return known[key] ? badge(known[key], `difficulty-${key}`) : node("span", "text-muted", "—");
  }

  function progress(value) {
    const key = String(value ?? "").toLowerCase();
    if (key === "ac" || key === "solved") return badge("Solved", "positive");
    if (key === "notac" || key === "attempted" || key === "not_ac") return badge("Attempted", "waiting");
    return node("span", "text-muted", "—");
  }

  function problemTitle(problem) {
    return problem.id ? `${problem.id}. ${problem.title}` : problem.title ?? problem.slug;
  }

  function table(columns) {
    const wrapper = node("div", "table-wrap");
    const item = node("table", "data-table");
    const head = node("thead");
    const row = node("tr");
    columns.forEach(([label, className]) => {
      const th = node("th", className, label);
      th.scope = "col";
      row.append(th);
    });
    head.append(row);
    const body = node("tbody");
    item.append(head, body);
    wrapper.append(item);
    return { wrapper, body };
  }

  function cell(value, className) {
    const td = node("td", className);
    if (typeof value === "string") td.textContent = value;
    else td.append(value);
    return td;
  }

  function problemList(problems, onProblem = openProblem, emptyText = "No problems match your search.") {
    if (!problems?.length) return empty(emptyText);
    const { wrapper, body } = table([["Problem", "title-column"], ["Difficulty", "difficulty-column"], ["Progress", "status-column"]]);
    for (const problem of problems) {
      const row = node("tr");
      const name = node("div", "problem-name");
      name.append(button(problemTitle(problem), () => onProblem(problem), "row-link"));
      if (problem.paidOnly) name.append(badge("Premium", "text-muted"));
      row.append(cell(name), cell(difficulty(problem.difficulty), "difficulty-column"),
        cell(progress(problem.status), "status-column"));
      body.append(row);
    }
    return wrapper;
  }

  function pagination(page, pageSize, total, change) {
    const group = node("div", "pagination");
    const status = node("span", "text-muted", total
      ? `${(page - 1) * pageSize + 1}–${Math.min(page * pageSize, total)} of ${total.toLocaleString()}`
      : "0 results");
    status.setAttribute("aria-live", "polite");
    const controls = node("div", "actions");
    const previous = button("Previous", () => change(page - 1));
    previous.disabled = page <= 1;
    const next = button("Next", () => change(page + 1));
    next.disabled = page * pageSize >= total;
    controls.append(previous, next);
    group.append(status, controls);
    return group;
  }

  function searchInput(label, value, placeholder) {
    const field = node("label", "field search-field");
    field.append(node("span", "sr-only", label));
    const input = node("input", "input");
    input.type = "search";
    input.placeholder = placeholder;
    input.value = value;
    field.append(input);
    return { field, input };
  }

  function renderDaily(card) {
    loadInto(card, "Loading today’s challenge…", () => getCached("daily", 120_000), problem => {
      const meta = node("div", "daily-meta");
      meta.append(node("div", "eyebrow", "Daily Challenge"), difficulty(problem.difficulty));
      const title = node("h2", "daily-title", problemTitle(problem));
      const text = node("div", "daily-copy");
      text.append(meta, title);
      const open = button("Open Daily Challenge", () => openProblem(problem), "button primary");
      card.append(text, open);
    });
  }

  function renderPractice(mount) {
    mount.append(heading("Practice"));
    const card = node("section", "daily-card");
    card.setAttribute("aria-label", "Daily Challenge");
    mount.append(card);
    renderDaily(card);
    const filters = navigation("Practice sections", sections, state.section, openPractice);
    mount.append(filters);
    const contents = node("section", "practice-content");
    mount.append(contents);
    ({
      problems: renderProblems,
      contests: renderContests,
      plans: renderPlans
    })[state.section](contents);
  }

  function renderProblems(mount) {
    const form = node("form", "toolbar search-toolbar");
    form.setAttribute("role", "search");
    form.setAttribute("aria-label", "Find LeetCode problems");
    const { field, input } = searchInput("Problem name or number", state.search, "Search by name or number");
    const fieldDifficulty = node("label", "field");
    fieldDifficulty.append(node("span", "sr-only", "Difficulty"));
    const select = node("select", "input");
    for (const [value, name] of [["", "Any difficulty"], ["EASY", "Easy"], ["MEDIUM", "Medium"], ["HARD", "Hard"]]) {
      const option = node("option", "", name);
      option.value = value;
      select.append(option);
    }
    select.value = state.difficulty;
    fieldDifficulty.append(select);
    const apply = node("button", "button", "Search");
    apply.type = "submit";
    form.append(field, fieldDifficulty, apply);
    const results = node("div");
    mount.append(form, results);

    const load = () => {
      const query = { search: state.search, difficulty: state.difficulty, page: state.page };
      loadInto(results, "Loading problems…", () => request("problems", query), ({ problems, total, page, pageSize }) => {
        results.append(problemList(problems), pagination(page, pageSize, total, next => {
          state.page = next;
          load();
        }));
      });
    };

    form.addEventListener("submit", event => {
      event.preventDefault();
      state.search = input.value.trim();
      state.difficulty = select.value;
      state.page = 1;
      load();
    });
    select.addEventListener("change", () => form.requestSubmit());
    load();
  }

  function contestState({ startTime, duration }) {
    const now = Date.now() / 1000;
    return startTime > now ? "Upcoming" : startTime + duration > now ? "Live" : "Past";
  }

  function contestDate(startTime) {
    const value = new Date(Number(startTime) * 1000);
    return Number.isNaN(value.valueOf()) ? "—" : new Intl.DateTimeFormat(undefined, {
      dateStyle: "medium", timeStyle: "short"
    }).format(value);
  }

  function contestBadge(contest) {
    const phase = contestState(contest);
    return badge(phase, phase === "Live" ? "positive" : phase === "Upcoming" ? "waiting" : undefined);
  }

  function renderContests(mount) {
    const toolbar = node("div", "toolbar contest-toolbar");
    const { field, input } = searchInput("Contest name", state.contestSearch, "Search contests");
    const choices = node("div", "segmented");
    choices.setAttribute("role", "group");
    choices.setAttribute("aria-label", "Contest dates");
    const tabs = [["current", "Live & upcoming"], ["past", "Past contests"]].map(([kind, label]) => {
      const control = button(label, () => {
        state.contestFilter = kind;
        state.contestPage = 1;
        refresh();
      }, "button");
      return { kind, control };
    });
    choices.append(...tabs.map(({ control }) => control));
    toolbar.append(choices, field);
    const results = node("div");
    mount.append(toolbar, results);
    let all;
    const refresh = () => {
      for (const { kind, control } of tabs) control.setAttribute("aria-pressed", String(kind === state.contestFilter));
      if (!all) return;
      const current = state.contestFilter === "current";
      const query = state.contestSearch.toLowerCase();
      const list = all.filter(contest => (contestState(contest) !== "Past") === current && contest.title.toLowerCase().includes(query))
        .sort((a, b) => current ? a.startTime - b.startTime : b.startTime - a.startTime);
      const size = 15;
      state.contestPage = Math.min(state.contestPage, Math.max(1, Math.ceil(list.length / size)));
      if (!list.length) {
        results.replaceChildren(empty(current ? "No live or upcoming contests found." : "No past contests match your search."));
        return;
      }
      const { wrapper, body } = table([["Contest", "title-column"], ["Starts", "date-column"], ["Status", "status-column"]]);
      for (const contest of list.slice((state.contestPage - 1) * size, state.contestPage * size)) {
        const row = node("tr");
        row.append(cell(button(contest.title, () => navigate({ kind: "contest", slug: contest.slug }), "row-link")),
          cell(contestDate(contest.startTime), "date-column"), cell(contestBadge(contest)));
        body.append(row);
      }
      results.replaceChildren(wrapper, pagination(state.contestPage, size, list.length, page => {
        state.contestPage = page;
        refresh();
      }));
    };
    input.addEventListener("input", () => {
      state.contestSearch = input.value.trim();
      state.contestPage = 1;
      refresh();
    });
    refresh();
    loadInto(results, "Loading contests…", () => getCached("contests", 60_000), data => {
      all = data;
      refresh();
    });
  }

  function renderContest(mount, view) {
    mount.append(button("Back to contests", () => openPractice("contests"), "back-link"));
    const body = node("div", "detail-body");
    mount.append(body);
    loadInto(body, "Loading contest…", () => request("contest", { slug: view.slug }), ({ contest, problems }) => {
      const actions = node("div", "toolbar detail-toolbar");
      const feedback = node("div", "action-feedback");
      const phase = contestState(contest);
      const subtitle = node("p", "contest-meta", contestDate(contest.startTime));
      subtitle.append(contestBadge(contest));
      const open = button(
        contest.registered === false && phase !== "Past" ? "Register on LeetCode" : "Open on LeetCode",
        () => runAction(open, "openContestSite", { slug: contest.slug }, feedback)
      );
      actions.append(subtitle, open);
      body.append(heading(contest.title), actions, feedback, node("h2", "section-title", "Contest Problems"));
      body.append(problemList(problems, problem => openProblem({ ...problem, contestSlug: contest.slug }),
        phase === "Upcoming" ? "Contest problems appear when the contest starts." : "LeetCode has not provided contest problems."));
    });
  }

  function planSlug(input) {
    const value = input.trim();
    if (/^[a-z0-9]+(?:-[a-z0-9]+)*$/.test(value)) return value;
    try {
      const url = new URL(value);
      const match = /^\/studyplan\/([a-z0-9]+(?:-[a-z0-9]+)*)\/?$/.exec(url.pathname);
      if (url.origin === "https://leetcode.com" && match) return match[1];
    } catch {}
    return undefined;
  }

  function renderPlans(mount) {
    const collection = node("div", "plan-grid");
    for (const [slug, title] of plans) {
      const item = button(title, () => navigate({ kind: "plan", slug }), "plan-card");
      collection.append(item);
    }
    const form = node("form", "toolbar search-toolbar plan-form");
    const { field, input } = searchInput("LeetCode study plan link or slug", "", "Study plan link or slug");
    const open = node("button", "button", "Open Study Plan");
    open.type = "submit";
    const feedback = node("div", "action-feedback");
    form.append(field, open);
    form.addEventListener("submit", event => {
      event.preventDefault();
      const slug = planSlug(input.value);
      if (slug) navigate({ kind: "plan", slug });
      else reportError(feedback, "Enter a LeetCode study plan link or slug.");
    });
    mount.append(collection, form, feedback);
  }

  function renderPlan(mount, view) {
    mount.append(button("Back to study plans", () => openPractice("plans"), "back-link"));
    const body = node("div", "detail-body");
    mount.append(body);
    loadInto(body, "Loading study plan…", () => request("plan", { slug: view.slug }), ({ title, problems }) => {
      body.append(heading(title), problemList(problems));
    });
  }

  function renderProblem(mount, view) {
    mount.append(button("Back", () => navigate(view.back ?? { kind: "practice" }), "back-link"));
    const body = node("div", "detail-body");
    mount.append(body);
    const data = { slug: view.ref.slug, contestSlug: view.ref.contestSlug };
    const renderStatement = problem => {
      body.append(heading(problemTitle(problem)));
      const meta = node("div", "problem-meta");
      if (problem.difficulty) meta.append(difficulty(problem.difficulty));
      if (problem.paidOnly) meta.append(badge("Premium"));
      if (problem.status) meta.append(progress(problem.status));
      if (problem.contestSlug) meta.append(badge(problem.contestSlug.replace(/-/g, " ")));
      body.append(meta);
      const actions = node("div", "actions problem-actions");
      const feedback = node("div", "action-feedback");
      const populateActions = solutionOpen => {
        actions.replaceChildren();
        if (problem.hasCpp && problem.canOpen) {
          const edit = button(solutionOpen ? "Focus C++ Editor" : "Open C++ Solution", () => {
            void runAction(edit, "openSolution", data, feedback, () => {
              if (body.isConnected) populateActions(true);
            });
          }, solutionOpen ? "button" : "button primary");
          actions.append(edit);
        }
        if (solutionOpen) {
          for (const [action, label] of [["runLocal", "Run Examples"], ["runRemote", "Run on LeetCode"], ["submit", "Submit Solution"]]) {
            const control = button(label, () => runAction(control, action, data, feedback),
              action === "runRemote" ? "button primary" : "button");
            actions.append(control);
          }
        }
      };
      populateActions(problem.solutionOpen);
      if (!problem.hasCpp) feedback.append(note("This problem has no C++ starter."));
      else if (!problem.canOpen) feedback.append(note("Open a trusted workspace folder to write a solution."));
      const statement = node("article", "problem-statement");
      statement.setAttribute("aria-label", "Problem statement");
      // This single HTML insertion is sanitized by the extension before it is sent to the webview.
      statement.innerHTML = problem.html;
      body.append(actions, feedback, statement);
    };
    if (view.loaded && typeof view.loaded.html === "string") renderStatement(view.loaded);
    else loadInto(body, "Loading problem…", () => request("problem", data), renderStatement);
  }

  function routeFromHost(message) {
    switch (message.route) {
      case "profile": return navigate({ kind: "profile" });
      case "problems": case "contests": case "plans": return openPractice(message.route);
      case "practice": return openPractice();
      case "daily": return openPractice("problems");
      case "problem": return openProblem(message.problem, message.problem);
    }
  }

  window.addEventListener("message", ({ data: message }) => {
    if (!message) return;
    if (message.type === "response") {
      const task = pending.get(message.id);
      if (!task) return;
      clearTimeout(task.timeout);
      pending.delete(message.id);
      if (message.error) task.reject(new Error(message.error));
      else task.resolve(message.data);
    } else if (message.type === "navigate") {
      routeFromHost(message);
    } else if (message.type === "accountChanged") {
      dataCache.clear();
      state.account = undefined;
      if (state.view.kind === "problem") state.view = { ...state.view, loaded: undefined };
      loadAccount();
      render();
    }
  });

  render();
  vscode.postMessage({ type: "ready" });
  loadAccount();
})();
