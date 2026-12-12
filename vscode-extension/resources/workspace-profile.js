(() => {
  "use strict";

  const number = new Intl.NumberFormat();
  const date = new Intl.DateTimeFormat(undefined, { month: "short", day: "numeric", year: "numeric" });
  const svgNs = "http://www.w3.org/2000/svg";
  const difficultyLevels = ["Easy", "Medium", "Hard"];
  let activeRender = 0;
  let lastAccount;
  let lastUsername;

  function element(tag, className, value) {
    const node = document.createElement(tag);
    if (className) node.className = className;
    if (value !== undefined) node.textContent = value;
    return node;
  }

  function button(label, handler, className = "button") {
    const action = element("button", className, label);
    action.type = "button";
    action.addEventListener("click", handler);
    return action;
  }

  function displayNumber(value) {
    return Number.isFinite(value) ? number.format(Math.round(value)) : "—";
  }

  function displayRank(value) {
    return Number.isFinite(value) && value > 0 ? `#${displayNumber(value)}` : "—";
  }

  function displayDate(time) {
    const value = new Date(time * 1_000);
    return Number.isFinite(value.valueOf()) ? date.format(value) : "";
  }

  function card(title, className = "") {
    const section = element("section", `profile-card ${className}`.trim());
    section.append(element("h2", "", title));
    return section;
  }

  function metric(label, value) {
    const row = element("div", "profile-metric");
    row.append(element("dt", "", label), element("dd", "", value));
    return row;
  }

  function solvedCard(profile) {
    const section = card("Problems solved", "profile-solved");
    const all = profile.solved ?? [];
    const lookup = new Map(all.map(row => [row.difficulty.toLowerCase(), row.count]));
    const counts = difficultyLevels.map(difficulty => lookup.get(difficulty.toLowerCase()));
    const summed = counts.some(Number.isFinite) ? counts.reduce((total, value) => total + (value ?? 0), 0) : undefined;
    const total = lookup.get("all") ?? summed;
    const headline = element("p", "profile-total");
    headline.append(element("strong", "", displayNumber(total)), element("span", "", "Total solved"));
    const breakdown = element("dl", "profile-breakdown");
    difficultyLevels.forEach((name, index) => {
      const row = metric(name, displayNumber(counts[index]));
      row.classList.add(`profile-difficulty-${name.toLowerCase()}`);
      breakdown.append(row);
    });
    section.append(headline, breakdown);
    return section;
  }

  function contestCard(profile) {
    const section = card("Contest standing", "profile-contests");
    const headline = element("p", "profile-total");
    headline.append(element("strong", "", displayNumber(profile.rating)), element("span", "", "Contest rating"));
    const metrics = element("dl", "profile-contest-metrics");
    metrics.append(metric("Global rank", displayRank(profile.ranking)), metric("Contests attended", displayNumber(profile.attended)));
    section.append(headline, metrics);
    return section;
  }

  function svg(tag, attributes = {}) {
    const node = document.createElementNS(svgNs, tag);
    Object.entries(attributes).forEach(([key, value]) => node.setAttribute(key, value));
    return node;
  }

  function ratingChart(history) {
    if (history.length < 2) return;
    const width = 520;
    const height = 160;
    const range = { left: 43, right: width - 11, top: 14, bottom: height - 22 };
    const low = Math.min(...history.map(row => row.rating));
    const high = Math.max(...history.map(row => row.rating));
    const step = Math.max(25, Math.ceil((high - low) / 75) * 25);
    const lower = Math.floor((low - step / 3) / step) * step;
    const upper = Math.ceil((high + step / 3) / step) * step;
    const start = history[0].time;
    const end = history[history.length - 1].time;
    const x = (row, index) => range.left + (range.right - range.left) *
      (start < end ? (row.time - start) / (end - start) : index / (history.length - 1));
    const y = rating => range.bottom - (range.bottom - range.top) * (rating - lower) / (upper - lower);
    const chart = svg("svg", {
      viewBox: `0 0 ${width} ${height}`,
      class: "profile-chart",
      role: "img",
      "aria-label": `Rating history from ${displayDate(start)} to ${displayDate(end)}. ${displayNumber(history[0].rating)} to ${displayNumber(history.at(-1).rating)}.`
    });
    for (const value of [upper, Math.round((upper + lower) / 2), lower]) {
      const baseline = y(value);
      chart.append(svg("line", { x1: range.left, x2: range.right, y1: baseline, y2: baseline, class: "profile-chart-grid" }));
      const label = svg("text", { x: range.left - 7, y: baseline + 4, "text-anchor": "end", class: "profile-chart-label" });
      label.textContent = displayNumber(value);
      chart.append(label);
    }
    const points = history.map((row, index) => `${x(row, index).toFixed(1)},${y(row.rating).toFixed(1)}`);
    chart.append(svg("polyline", { points: points.join(" "), class: "profile-chart-trend" }));
    const latest = history.at(-1);
    chart.append(svg("circle", { cx: x(latest, history.length - 1), cy: y(latest.rating), r: 4, class: "profile-chart-point" }));
    const dates = element("div", "profile-chart-dates");
    dates.append(element("span", "", displayDate(start)), element("span", "", displayDate(end)));
    const figure = element("figure", "profile-chart-area");
    figure.append(chart, dates);
    return figure;
  }

  function historyCard(profile) {
    const section = card("Contest history");
    const history = (profile.contestHistory ?? [])
      .filter(item => Number.isFinite(item.time) && Number.isFinite(item.rating))
      .sort((a, b) => a.time - b.time);
    const chart = ratingChart(history);
    if (chart) section.append(chart);
    if (!history.length) {
      section.append(element("p", "profile-empty", "No contest results to display."));
      return section;
    }
    const list = element("ul", "profile-list profile-history");
    for (const row of history.slice(-5).reverse()) {
      const entry = element("li");
      const title = element("div", "profile-list-main");
      title.append(element("strong", "", row.title), element("small", "", displayDate(row.time)));
      const result = element("div", "profile-list-end");
      result.append(element("span", "", displayNumber(row.rating)));
      if (Number.isFinite(row.rank) && row.rank > 0) result.append(element("small", "", displayRank(row.rank)));
      entry.append(title, result);
      list.append(entry);
    }
    section.append(list);
    return section;
  }

  function recentCard(profile, openProblem, showError, problemDifficulty) {
    const section = card("Recently accepted");
    const submissions = profile.recentAccepted ?? [];
    if (!submissions.length) {
      section.append(element("p", "profile-empty", "No recent accepted solutions to display."));
      return section;
    }
    const list = element("ul", "profile-list profile-recent");
    for (const recent of submissions.slice(0, 8)) {
      const entry = element("li");
      const title = button(recent.title, () => {
        Promise.resolve().then(() => openProblem({ slug: recent.slug, title: recent.title }))
          .catch(error => showError(error, "Could not open this problem."));
      }, "profile-link");
      entry.append(title, problemDifficulty(recent));
      const date = displayDate(recent.time);
      if (date) entry.append(element("small", "", date));
      list.append(entry);
    }
    section.append(list);
    return section;
  }

  function identity(profile, account, refresh) {
    const mine = profile.username.toLowerCase() === account.username?.toLowerCase();
    const header = element("header", "profile-identity");
    const initial = element("span", "profile-initial", profile.username.slice(0, 1).toUpperCase());
    initial.setAttribute("aria-hidden", "true");
    const text = element("div", "profile-identity-text");
    const name = profile.realName?.trim();
    text.append(element("h2", "", name || profile.username), element("p", "", name ? `@${profile.username}` : (mine ? "Connected account" : "Public profile")));
    if (name && mine) text.append(element("small", "profile-account-label", "Connected account"));
    if (profile.about?.trim()) text.append(element("p", "profile-about", profile.about.trim()));
    const stats = element("dl", "profile-activity");
    if (Number.isFinite(profile.profileRanking) && profile.profileRanking > 0) {
      stats.append(metric("Problem rank", displayRank(profile.profileRanking)));
    }
    if (Number.isFinite(profile.streak)) stats.append(metric("Streak", `${displayNumber(profile.streak)} days`));
    if (Number.isFinite(profile.activeDays)) stats.append(metric("Active days", displayNumber(profile.activeDays)));
    header.append(initial, text);
    if (stats.childElementCount) header.append(stats);
    header.append(button("Refresh", refresh));
    return header;
  }

  window.renderWorkspaceProfile = function ({ mount, request, openProblem, problemDifficulty, account = {}, onResume }) {
    const render = ++activeRender;
    const accountKey = `${account.username ?? ""}\n${account.defaultUsername ?? ""}`;
    if (lastAccount !== accountKey) {
      lastAccount = accountKey;
      lastUsername = account.username || account.defaultUsername || "";
    }

    const page = element("section", "workspace-page profile-page");
    const heading = element("header", "profile-heading");
    const title = element("h1", "page-title", "Profile");
    title.tabIndex = -1;
    title.setAttribute("data-page-title", "");
    const headingTop = element("div", "profile-heading-top");
    const accountActions = element("div", "profile-account-actions");
    accountActions.setAttribute("role", "group");
    accountActions.setAttribute("aria-label", "LeetCode account");
    const accountButton = (label, action, fallback) => button(label, async event => {
      const control = event.currentTarget;
      control.disabled = true;
      try {
        await request(action);
      } catch (error) {
        showError(error, fallback);
      } finally {
        control.disabled = false;
      }
    });
    if (account.username) {
      accountActions.append(
        accountButton("Switch account", "signIn", "Could not sign in to LeetCode."),
        accountButton("Disconnect", "disconnect", "Could not disconnect from LeetCode.")
      );
    } else {
      accountActions.append(accountButton("Sign in", "signIn", "Could not sign in to LeetCode."));
    }
    headingTop.append(title, accountActions);
    const form = element("form", "profile-lookup");
    const label = element("label", "profile-field");
    label.append(element("span", "", "LeetCode username"));
    const username = element("input");
    username.type = "text";
    username.name = "username";
    username.placeholder = "Find a public profile";
    username.autocomplete = "off";
    username.spellcheck = false;
    username.maxLength = 80;
    username.required = true;
    username.value = lastUsername;
    label.append(username);
    const search = element("button", "button primary", "View profile");
    search.type = "submit";
    form.append(label, search);
    let personal;
    if (account.username) {
      personal = button("My profile", () => {
        username.value = account.username;
        void load(account.username);
      });
      personal.hidden = lastUsername.toLowerCase() === account.username.toLowerCase();
      form.append(personal);
    }
    heading.append(headingTop, form);
    const status = element("p", "profile-status");
    status.hidden = true;
    status.setAttribute("role", "status");
    const body = element("div", "profile-body");
    page.append(heading, status, body);
    mount.replaceChildren(page);

    let loading = 0;
    let requestedUsername = lastUsername;
    function showError(error, fallback) {
      if (render !== activeRender || !page.isConnected) return;
      status.hidden = false;
      status.dataset.kind = "error";
      status.textContent = error?.message || fallback;
    }

    function empty(message) {
      const section = element("section", "profile-card profile-empty-state");
      section.append(element("p", "", message));
      body.replaceChildren(section);
    }

    async function load(name, resume = false) {
      requestedUsername = name;
      const sequence = ++loading;
      const keepContent = resume && body.hasChildNodes();
      status.hidden = keepContent;
      status.dataset.kind = "loading";
      status.textContent = "Loading profile…";
      search.disabled = true;
      form.setAttribute("aria-busy", "true");
      try {
        const profile = await request("profile", name ? { username: name } : undefined);
        if (sequence !== loading || render !== activeRender || !page.isConnected) return;
        status.hidden = true;
        if (!profile) {
          empty("Sign in to see your profile, or enter a public LeetCode username.");
          return;
        }
        lastUsername = profile.username;
        if (!resume || username.value.trim() === name) username.value = profile.username;
        if (personal) personal.hidden = profile.username.toLowerCase() === account.username.toLowerCase();
        const summaries = element("div", "profile-summary-grid");
        summaries.append(solvedCard(profile), contestCard(profile));
        const details = element("div", "profile-detail-grid");
        details.append(historyCard(profile), recentCard(profile, openProblem, showError, problemDifficulty));
        body.replaceChildren(identity(profile, account, () => { void load(profile.username); }), summaries, details);
      } catch (error) {
        if (sequence === loading && render === activeRender && page.isConnected && !keepContent) {
          body.replaceChildren();
          if (personal) personal.hidden = false;
          showError(error, "Could not load the LeetCode profile. Try again.");
        }
      } finally {
        if (sequence === loading) {
          search.disabled = false;
          form.removeAttribute("aria-busy");
        }
      }
    }

    form.addEventListener("submit", event => {
      event.preventDefault();
      const name = username.value.trim();
      if (name) void load(name);
    });
    onResume?.(() => {
      if (requestedUsername) void load(requestedUsername, true);
    });
    if (lastUsername) void load(lastUsername);
    else empty("Sign in to see your profile, or enter a public LeetCode username.");
  };
})();
