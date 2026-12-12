"use strict";

(() => {
  const vscode = acquireVsCodeApi();
  const root = document.querySelector("#app");
  const pending = new Map();
  let requestId = 0;
  const sections = [["problems", "Problem Set"], ["calendar", "Daily Calendar"], ["contests", "Contests"], ["plans", "Study Plans"]];
  const plans = [["leetcode-75", "LeetCode 75"], ["top-interview-150", "Top Interview 150"]];
  const difficultyTiers = { easy: "Easy", medium: "Medium", hard: "Hard" };
  const calendarMonthLabel = new Intl.DateTimeFormat(undefined, { month: "long", year: "numeric", timeZone: "UTC" });
  const calendarDateLabel = new Intl.DateTimeFormat(undefined, { dateStyle: "full", timeZone: "UTC" });
  const recentlySolved = new Set();
  const state = {
    view: { kind: "practice" },
    section: "problems",
    search: "",
    difficulty: "",
    recheckFailed: false,
    page: 1,
    contestFilter: "current",
    contestSearch: "",
    contestPage: 1,
    calendarMonth: new Date().toISOString().slice(0, 7),
    account: undefined
  };
  const dataCache = new Map();
  const activeLoads = new Map();
  const idleThreshold = 60_000;
  let lastContact = Date.now();
  let lastResume = lastContact;
  let lastTimerTick = lastContact;
  let networkResumeTimer;
  let headerAccount;
  let accountRevision = 0;
  let problemRatings = {};
  let ratingRevision = 0;
  let contestEndTimer;

  function request(action, data) {
    const id = ++requestId;
    return new Promise((resolve, reject) => {
      const timeout = setTimeout(() => {
        pending.delete(id);
        reject(new Error("VS Code took too long to respond. Try again."));
      }, 360_000);
      pending.set(id, { action, resolve, reject, timeout });
      vscode.postMessage({ type: "request", id, action, data });
    });
  }

  function getCached(action, maxAge, data, key = action) {
    const now = Date.now();
    const cached = dataCache.get(key);
    if (cached && cached.until > now) return cached.promise;
    const promise = request(action, data).catch(error => {
      if (dataCache.get(key)?.promise === promise) dataCache.delete(key);
      throw error;
    });
    dataCache.set(key, { promise, until: now + maxAge });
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
      const changed = state.account === undefined || state.account.username !== account?.username ||
        state.account.defaultUsername !== account?.defaultUsername;
      state.account = account ?? {};
      renderAccount();
      if (state.view.kind === "profile" && changed) render();
    } catch {
      if (key !== accountRevision || state.account) return;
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
    clearTimeout(contestEndTimer);
    activeLoads.clear();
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
      else window.renderWorkspaceProfile?.({
        mount: content, request, openProblem, problemDifficulty, account: state.account,
        onResume: reload => activeLoads.set(content, reload)
      });
      return;
    }
    switch (state.view.kind) {
      case "problem": return renderProblem(content, state.view);
      case "contest": return renderContest(content, state.view);
      case "plan": return renderPlan(content, state.view);
      default: return renderPractice(content);
    }
  }

  async function loadInto(container, loading, getData, renderData, resume = false) {
    const reload = () => loadInto(container, loading, getData, renderData);
    activeLoads.set(container, () => loadInto(container, loading, getData, renderData, true));
    const generation = (container.loadGeneration ?? 0) + 1;
    container.loadGeneration = generation;
    const keepContent = resume && container.dataset.loaded === "true";
    container.setAttribute("aria-busy", "true");
    if (!keepContent) {
      delete container.dataset.loaded;
      container.replaceChildren(note(loading));
    }
    const isCurrent = () => container.isConnected && container.loadGeneration === generation;
    try {
      const result = await getData();
      if (!isCurrent()) return;
      delete container.dataset.loaded;
      container.replaceChildren();
      renderData(result);
      container.dataset.loaded = "true";
    } catch (error) {
      if (isCurrent() && container.dataset.loaded !== "true") reportError(container, error, reload);
    } finally {
      if (isCurrent()) container.removeAttribute("aria-busy");
    }
  }

  function resumeConnection(force = false) {
    const now = Date.now();
    if (document.hidden || navigator.onLine === false || now - lastResume < 5_000 ||
        (!force && now - Math.max(lastContact, lastResume) < idleThreshold)) return;
    lastResume = now;
    dataCache.clear();
    void loadAccount();
    for (const [container, reload] of activeLoads) {
      if (!container.isConnected) continue;
      if (state.view.kind === "problem" && (state.view.ref.contestSlug || container.dataset.loaded === "true")) continue;
      reload();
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

  function updateProblemDifficulty(target) {
    const tier = target.dataset.officialDifficulty.toLowerCase();
    const label = Object.hasOwn(difficultyTiers, tier) ? difficultyTiers[tier] : undefined;
    const rating = problemRatings[target.dataset.ratingSlug];
    const rated = Number.isInteger(rating);
    if (!rated && !label) {
      const missing = node("span", "text-muted", "—");
      missing.title = "Difficulty unavailable";
      missing.append(node("span", "sr-only", " Difficulty unavailable"));
      target.replaceChildren(missing);
      return;
    }
    const value = badge(rated ? String(rating) : label, label ? `difficulty-${tier}` : undefined);
    if (rated) {
      value.classList.add("difficulty-rating");
      value.title = "Unofficial difficulty rating from Zerotrac";
      value.append(node("span", "sr-only", " unofficial difficulty rating"));
    }
    target.replaceChildren(value);
  }

  function problemDifficulty(problem) {
    const target = node("span", "problem-difficulty");
    target.dataset.ratingSlug = problem.slug;
    target.dataset.officialDifficulty = problem.difficulty ?? "";
    updateProblemDifficulty(target);
    return target;
  }

  async function refreshProblemRatings(force = false) {
    const revision = ++ratingRevision;
    try {
      const ratings = await request("problemRatings", { force });
      if (revision !== ratingRevision || !ratings) return;
      problemRatings = ratings;
      root.querySelectorAll("[data-rating-slug]").forEach(updateProblemDifficulty);
    } catch {
      // Keep the last displayed ratings during a failed refresh.
    }
  }

  function problemStatusKind(value) {
    const key = String(value ?? "").toLowerCase();
    if (key === "ac" || key === "solved") return "solved";
    if (key === "notac" || key === "attempted" || key === "not_ac") return "attempted";
  }

  function problemStatus(value) {
    const kind = problemStatusKind(value);
    const marker = node("span", "problem-status");
    if (kind) {
      const status = kind === "solved" ? "Solved" : "Attempted";
      marker.classList.add(`problem-status--${kind}`);
      marker.title = status;
      marker.append(node("span", "sr-only", status));
    } else {
      marker.setAttribute("aria-hidden", "true");
    }
    return marker;
  }

  function markProblemTitleSolved(mount) {
    const title = mount.querySelector("[data-page-title]");
    if (!title || title.querySelector(".problem-title-status")) return;
    const marker = problemStatus("ac");
    marker.classList.add("problem-title-status");
    title.append("\u00a0", marker);
    mount.querySelector(".problem-attempted")?.remove();
  }

  function problemTitle(problem) {
    if (problem.id && problem.title) return `${problem.id}. ${problem.title}`;
    return problem.title ?? problem.slug ?? `#${problem.id}`;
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

  function problemList(problems, onProblem, emptyText = "No problems match your search.", rechecks = false) {
    if (!problems?.length) return empty(emptyText);
    const columns = [["Problem", rechecks ? undefined : "title-column"], ["Difficulty", "difficulty-column"]];
    if (rechecks) columns.push(["Recheck verdict", "recheck-verdict-column"]);
    const { wrapper, body } = table(columns);
    for (const problem of problems) {
      const row = node("tr");
      const name = node("div", "problem-name");
      const open = button(problemTitle(problem), () => {
        if (onProblem) onProblem(problem, open);
        else openProblem(problem);
      }, "row-link");
      name.append(open);
      if (problem.paidOnly) name.append(badge("Premium", "text-muted"));
      const title = node("div", "problem-row-title");
      if (!rechecks) title.append(problemStatus(problem.status));
      title.append(name);
      row.append(cell(title), cell(problemDifficulty(problem), "difficulty-column"));
      if (rechecks) row.append(cell(problem.recheckVerdict, "recheck-verdict-column"));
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
      card.dataset.dailyProblem = problem.slug;
      const meta = node("div", "daily-meta");
      meta.append(node("div", "eyebrow", "Daily Challenge"), problemDifficulty(problem));
      const title = node("h2", "daily-title", problemTitle(problem));
      if (problem.dailyCompleted) {
        const marker = problemStatus("ac");
        marker.classList.add("problem-title-status");
        title.append("\u00a0", marker);
      }
      const text = node("div", "daily-copy");
      text.append(meta, title);
      const open = button("Open Daily Challenge", () => openProblem(problem), "button primary");
      card.append(text, open);
    });
  }

  function setCalendarDayStatus(day, status) {
    const marker = problemStatus(status);
    const header = day.querySelector(".calendar-day-top");
    header.querySelector(".problem-status")?.remove();
    header.append(marker);
    day.setAttribute("aria-label", [day.title, marker.title].filter(Boolean).join(" · "));
  }

  function calendarGrid(month, entries) {
    const today = new Date().toISOString().slice(0, 10);
    const challenges = new Map(entries.map(({ date, problem }) => [date, problem]));
    const first = new Date(`${month}-01T00:00:00Z`);
    const last = new Date(first);
    last.setUTCMonth(first.getUTCMonth() + 1, 0);
    const calendar = node("table", "calendar-grid");
    calendar.setAttribute("aria-labelledby", "daily-calendar-month");
    const head = node("thead");
    const labels = node("tr");
    for (const day of ["Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"]) {
      const label = node("th", "", day.slice(0, 3));
      label.scope = "col";
      label.setAttribute("aria-label", day);
      labels.append(label);
    }
    head.append(labels);
    calendar.append(head);

    const body = node("tbody");
    const offset = first.getUTCDay();
    const size = Math.ceil((offset + last.getUTCDate()) / 7) * 7;
    let row;
    for (let i = 0; i < size; i++) {
      if (i % 7 === 0) {
        row = node("tr");
        body.append(row);
      }
      const cell = node("td");
      row.append(cell);
      const number = i - offset + 1;
      if (number < 1 || number > last.getUTCDate()) continue;
      const date = `${month}-${String(number).padStart(2, "0")}`;
      const problem = date <= today ? challenges.get(date) : undefined;
      const day = problem
        ? button("", () => openProblem(problem), "calendar-day calendar-day--open")
        : node("span", "calendar-day calendar-day--empty");
      const header = node("span", "calendar-day-top");
      header.append(node("span", "calendar-day-number", String(number)));
      day.append(header);
      if (date === today) day.setAttribute("aria-current", "date");
      if (problem) {
        day.dataset.calendarProblem = problem.slug;
        day.title = `${calendarDateLabel.format(new Date(date + "T00:00:00Z"))} · ${problemTitle(problem)}`;
        setCalendarDayStatus(day, recentlySolved.has(problem.slug) ? "ac" : problem.status);
        const difficulty = problemDifficulty(problem);
        difficulty.id = `calendar-difficulty-${date}`;
        day.setAttribute("aria-describedby", difficulty.id);
        day.append(node("span", "calendar-problem-title", problem.title), difficulty);
      }
      cell.append(day);
    }
    calendar.append(body);
    return calendar;
  }

  function renderCalendar(mount) {
    const section = node("section", "daily-calendar");
    section.setAttribute("aria-label", "Daily Challenge Calendar");
    const toolbar = node("div", "toolbar calendar-toolbar");
    const title = node("h2", "calendar-month");
    title.id = "daily-calendar-month";
    title.setAttribute("aria-live", "polite");
    const controls = node("div", "actions");
    const previous = button("Previous month", () => change(-1));
    const next = button("Next month", () => change(1));
    const current = button("This month", () => {
      state.calendarMonth = new Date().toISOString().slice(0, 7);
      load();
    });
    controls.append(previous, next, current);
    toolbar.append(title, controls);
    const body = node("div", "calendar-body");
    section.append(toolbar, body, node("p", "calendar-time-zone", "Dates follow LeetCode’s UTC reset."));
    mount.append(section);

    function change(offset) {
      const date = new Date(`${state.calendarMonth}-01T00:00:00Z`);
      date.setUTCMonth(date.getUTCMonth() + offset);
      state.calendarMonth = date.toISOString().slice(0, 7);
      load();
    }

    function load() {
      const { calendarMonth: month } = state;
      const thisMonth = new Date().toISOString().slice(0, 7);
      title.textContent = calendarMonthLabel.format(new Date(`${month}-01T00:00:00Z`));
      previous.disabled = month === "0001-01";
      next.disabled = current.disabled = month >= thisMonth;
      loadInto(body, "Loading daily challenges…",
        () => getCached("dailyCalendar", 60_000, { month }, `calendar:${month}`),
        entries => {
          body.append(calendarGrid(month, entries));
          if (!entries.length) body.append(empty("No daily challenges are available for this month."));
        });
    }
    load();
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
      calendar: renderCalendar,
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
    fieldDifficulty.append(node("span", "sr-only", "LeetCode difficulty tier"));
    const select = node("select", "input");
    for (const [value, name] of [["", "Any LeetCode tier"], ["EASY", "Easy"], ["MEDIUM", "Medium"], ["HARD", "Hard"]]) {
      const option = node("option", "", name);
      option.value = value;
      select.append(option);
    }
    select.value = state.difficulty;
    fieldDifficulty.append(select);
    const fieldRecheck = node("label", "field");
    fieldRecheck.append(node("span", "sr-only", "Legacy Recheck filter"));
    const recheck = node("select", "input");
    for (const [value, label] of [["", "All problems"], ["failed", "Failed rechecks"]]) {
      const option = node("option", "", label);
      option.value = value;
      recheck.append(option);
    }
    recheck.value = state.recheckFailed ? "failed" : "";
    fieldRecheck.append(recheck);
    const apply = node("button", "button", "Search");
    apply.type = "submit";
    form.append(field, fieldDifficulty, fieldRecheck, apply);
    const feedback = node("div", "action-feedback");
    const results = node("div");
    mount.append(form, feedback, results);

    const load = () => {
      const query = { search: state.search, difficulty: state.difficulty, page: state.page };
      const failedOnly = state.recheckFailed;
      const getProblems = failedOnly ? async () => {
        const failures = await getCached("legacyRecheckFailures", 30_000);
        const search = query.search.toLowerCase().replace(/^#(?=\d)/, "");
        const matches = failures.filter(problem =>
          (!query.difficulty || problem.difficulty?.toUpperCase() === query.difficulty) &&
          (!search || problemTitle(problem).toLowerCase().includes(search)));
        const pageSize = 30;
        const start = (query.page - 1) * pageSize;
        return { problems: matches.slice(start, start + pageSize), total: matches.length, page: query.page, pageSize };
      } : () => request("problems", query);
      const openFailure = (problem, control) => {
        if (problem.slug) openProblem(problem);
        else void runAction(control, "openLegacySource", { id: problem.id }, feedback);
      };
      feedback.replaceChildren();
      loadInto(results, failedOnly ? "Loading failed rechecks…" : "Loading problems…", getProblems,
        ({ problems, total, page, pageSize }) => {
          const list = failedOnly ? problemList(problems, openFailure, "No failed rechecks match these filters.", true)
            : problemList(problems);
          results.append(list, pagination(page, pageSize, total, next => {
            state.page = next;
            load();
          }));
        });
    };

    form.addEventListener("submit", event => {
      event.preventDefault();
      state.search = input.value.trim();
      state.difficulty = select.value;
      if (recheck.value === "failed" && (!state.recheckFailed || event.submitter === apply)) {
        dataCache.delete("legacyRecheckFailures");
      }
      state.recheckFailed = recheck.value === "failed";
      state.page = 1;
      load();
    });
    select.addEventListener("change", () => form.requestSubmit());
    recheck.addEventListener("change", () => form.requestSubmit());
    mount.addEventListener("legacyRechecksChanged", () => {
      if (state.recheckFailed) load();
    });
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
      clearTimeout(contestEndTimer);
      const actions = node("div", "toolbar detail-toolbar");
      const feedback = node("div", "action-feedback");
      const phase = contestState(contest);
      const subtitle = node("p", "contest-meta", contestDate(contest.startTime));
      const phaseBadge = contestBadge(contest);
      subtitle.append(phaseBadge);
      if (phase === "Live") {
        const remaining = (contest.startTime + contest.duration) * 1000 - Date.now();
        contestEndTimer = setTimeout(() => {
          phaseBadge.replaceWith(contestBadge(contest));
          void refreshProblemRatings(true);
        }, Math.max(0, remaining));
      }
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
      meta.append(problemDifficulty({ ...problem, difficulty: problem.difficulty ?? view.ref.difficulty }));
      if (problem.paidOnly) meta.append(badge("Premium"));
      const status = problemStatusKind(problem.status);
      const solved = status === "solved" || recentlySolved.has(problem.slug);
      if (status === "attempted" && !solved) {
        const attempted = badge("Attempted", "waiting");
        attempted.classList.add("problem-attempted");
        meta.append(attempted);
      }
      if (problem.contestSlug) meta.append(badge(problem.contestSlug.replace(/-/g, " ")));
      body.append(meta);
      if (solved) markProblemTitleSolved(body);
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
          for (const [action, label] of [["runLocal", "Run Examples"], ["runRemote", "Run on LeetCode"],
            ["submit", "Submit Solution"], ["pushGitHub", "Push to GitHub"]]) {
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
      if (!message.error && task.action !== "problemRatings") lastContact = Date.now();
      clearTimeout(task.timeout);
      pending.delete(message.id);
      if (message.error) task.reject(new Error(message.error));
      else task.resolve(message.data);
    } else if (message.type === "navigate") {
      routeFromHost(message);
    } else if (message.type === "resume") {
      resumeConnection();
    } else if (message.type === "accountChanged") {
      dataCache.clear();
      recentlySolved.clear();
      state.account = undefined;
      if (state.view.kind === "problem") state.view = { ...state.view, loaded: undefined };
      loadAccount();
      render();
    } else if (message.type === "problemSolved") {
      recentlySolved.add(message.slug);
      dataCache.delete("legacyRecheckFailures");
      root.querySelector(".practice-content")?.dispatchEvent(new Event("legacyRechecksChanged"));
      dataCache.delete("daily");
      const daily = root.querySelector(".daily-card");
      if (daily && (!daily.dataset.dailyProblem || daily.dataset.dailyProblem === message.slug)) renderDaily(daily);
      if (state.view.kind === "problem" && state.view.ref.slug === message.slug) {
        markProblemTitleSolved(root);
      }
      root.querySelectorAll("[data-calendar-problem]").forEach(day => {
        if (day.dataset.calendarProblem === message.slug) setCalendarDayStatus(day, "ac");
      });
    }
  });

  render();
  vscode.postMessage({ type: "ready" });
  loadAccount();
  void refreshProblemRatings();
  setInterval(() => {
    if (!document.hidden) void refreshProblemRatings(true);
  }, 5 * 60_000);
  setInterval(() => {
    const now = Date.now();
    if (now - lastTimerTick > idleThreshold) resumeConnection(true);
    lastTimerTick = now;
  }, 30_000);
  window.addEventListener("online", () => {
    clearTimeout(networkResumeTimer);
    const wait = 5_000 - (Date.now() - lastResume);
    if (wait <= 0) resumeConnection(true);
    else networkResumeTimer = setTimeout(() => resumeConnection(true), wait);
  });
  window.addEventListener("pointerdown", () => resumeConnection(), { passive: true });
  window.addEventListener("keydown", () => resumeConnection());
  document.addEventListener("visibilitychange", () => {
    if (!document.hidden) {
      resumeConnection();
      void refreshProblemRatings();
    }
  });
})();
