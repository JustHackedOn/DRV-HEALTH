// hds desktop dashboard.
//
// Renders what the Rust engine returns and nothing else: every label is built
// in Rust, device strings are inserted with textContent (never innerHTML, they
// come from the drive's firmware), and a missing value shows as "n/a".

const core = globalThis.__TAURI__?.core;

const state = {
  profile: "hds",
  scan: null,
  selectedId: null,
  tab: "overview",
  busy: false,
};

const els = {
  profile: document.getElementById("profile"),
  scan: document.getElementById("scan"),
  theme: document.getElementById("theme"),
  notice: document.getElementById("notice"),
  summary: document.getElementById("summary"),
  cards: document.getElementById("cards"),
  empty: document.getElementById("empty"),
  status: document.getElementById("status"),
  captureForm: document.getElementById("capture-form"),
  capturePath: document.getElementById("capture-path"),
  detail: document.getElementById("detail"),
};

const TABS = [
  { id: "overview", label: "Overview" },
  { id: "smart", label: "SMART" },
  { id: "notes", label: "Notes" },
];

// --------------------------------------------------------------- DOM helper

function h(tag, props = {}, ...children) {
  const node = document.createElement(tag);
  for (const [key, value] of Object.entries(props)) {
    if (value === null || value === undefined || value === false) continue;
    if (key === "class") node.className = value;
    else if (key === "text") node.textContent = value;
    else if (key === "dataset") Object.assign(node.dataset, value);
    else if (key.startsWith("on") && typeof value === "function") {
      node.addEventListener(key.slice(2), value);
    } else if (value === true) node.setAttribute(key, "");
    else node.setAttribute(key, String(value));
  }
  appendChildren(node, children);
  return node;
}

function appendChildren(node, children) {
  for (const child of children.flat(Infinity)) {
    if (child === null || child === undefined || child === false) continue;
    node.append(child instanceof Node ? child : document.createTextNode(String(child)));
  }
}

const SVG_NS = "http://www.w3.org/2000/svg";

function svg(tag, attrs = {}) {
  const node = document.createElementNS(SVG_NS, tag);
  for (const [key, value] of Object.entries(attrs)) node.setAttribute(key, String(value));
  return node;
}

// ------------------------------------------------------------------- theme

const THEME_KEY = "hds.theme";

function storedTheme() {
  try {
    return localStorage.getItem(THEME_KEY) ?? "auto";
  } catch {
    return "auto";
  }
}

function resolvedTheme() {
  const explicit = document.documentElement.dataset.theme;
  if (explicit === "light" || explicit === "dark") return explicit;
  return matchMedia("(prefers-color-scheme: light)").matches ? "light" : "dark";
}

function applyTheme(value) {
  if (value === "light" || value === "dark") {
    document.documentElement.dataset.theme = value;
  } else {
    delete document.documentElement.dataset.theme;
  }
  try {
    localStorage.setItem(THEME_KEY, value);
  } catch {
    /* private mode: theme simply does not persist */
  }
}

// ------------------------------------------------------------------- status

function setStatus(message, level = "") {
  els.status.textContent = message;
  if (level) els.status.dataset.level = level;
  else delete els.status.dataset.level;
}

function showNotice(level, message, action) {
  els.notice.replaceChildren(message);
  els.notice.dataset.level = level;
  if (action) {
    els.notice.append(
      h(
        "button",
        {
          class: "btn btn-quiet notice-action",
          type: "button",
          onclick: action.onClick,
          text: action.label,
        },
        null,
      ),
    );
  }
  els.notice.hidden = false;
}

function hideNotice() {
  els.notice.hidden = true;
  els.notice.replaceChildren();
  delete els.notice.dataset.level;
}

function setBusy(busy) {
  state.busy = busy;
  els.scan.disabled = busy;
  els.scan.setAttribute("aria-busy", busy ? "true" : "false");
}

// -------------------------------------------------------------------- data

async function invoke(command, args) {
  if (!core?.invoke) {
    throw new Error(
      "No desktop bridge: start this dashboard with `cargo run -p hds-gui`.",
    );
  }
  return core.invoke(command, args);
}

async function runScan() {
  if (state.busy) return;
  setBusy(true);
  setStatus("scanning drives…");
  try {
    const scan = await invoke("scan", { profile: state.profile });
    renderScan(scan, "live");
    setStatus(`scanned ${countLabel(scan.drives.length, "drive")} · ${formatTime(scan.scanned_at)}`, "ok");
  } catch (error) {
    setStatus("scan failed", "error");
    showNotice("error", `Scan failed: ${String(error)}`);
  } finally {
    setBusy(false);
  }
}

async function loadCapture(path) {
  if (!path || state.busy) return;
  setBusy(true);
  setStatus(`reading ${path}…`);
  try {
    const scan = await invoke("load_capture", { path, profile: state.profile });
    renderScan(scan, "capture");
    els.capturePath.value = path;
    setStatus(`capture loaded · ${countLabel(scan.drives.length, "drive")}`, "ok");
  } catch (error) {
    setStatus("capture failed", "error");
    showNotice("error", `Could not read that capture: ${String(error)}`);
  } finally {
    setBusy(false);
  }
}

function countLabel(count, noun) {
  return `${count} ${noun}${count === 1 ? "" : "s"}`;
}

function formatTime(iso) {
  const date = new Date(iso);
  if (Number.isNaN(date.getTime())) return "just now";
  return date.toLocaleString(undefined, {
    dateStyle: "medium",
    timeStyle: "short",
  });
}

// ------------------------------------------------------------------ render

function renderScan(scan, kind) {
  state.scan = scan;
  state.selectedId = null;

  renderSummary(scan);
  renderCards(scan);
  renderNotice(scan, kind);
}

function renderNotice(scan, kind) {
  const failed = scan.drives.filter((drive) => drive.has_error).length;
  if (kind === "live" && !scan.host.elevated) {
    const reason = scan.host.elevation_note ? ` Elevation failed: ${scan.host.elevation_note}.` : "";
    showNotice(
      "warning",
      `No raw device access: raw SMART needs root.${reason} Drives are listed, scores show n/a and every refusal is explained on the drive card. Run \`sudo hds probe --out live.json\` and drop that file here for full data.`,
    );
    return;
  }
  if (kind === "capture") {
    showNotice("info", `Read-only view of capture ${scan.source.label}.`);
    return;
  }
  if (failed > 0) {
    showNotice(
      "error",
      `${countLabel(failed, "drive")} could not be read; the reason is on each card.`,
    );
    return;
  }
  hideNotice();
}

function renderSummary(scan) {
  const worst = worstVerdict(scan.drives);
  const items = [
    ["Drives", String(scan.drives.length)],
    ["Worst verdict", verdictText(worst)],
    ["Source", scan.source.kind === "capture" ? "capture" : "live hardware"],
    ["Host", scan.host.hostname ?? `${scan.host.os} ${scan.host.arch}`],
    [scan.source.kind === "capture" ? "Captured" : "Scanned", formatTime(scan.scanned_at)],
    ["Engine", scan.engine],
  ];

  els.summary.replaceChildren(
    ...items.map(([label, value]) =>
      h(
        "div",
        { class: "summary-item" },
        h("span", { class: "summary-label", text: label }),
        h("span", { class: "summary-value", text: value }),
      ),
    ),
  );
  els.summary.hidden = false;
}

const VERDICT_RANK = { critical: 0, warning: 1, unknown: 2, not_computed: 3, healthy: 4 };

function worstVerdict(drives) {
  if (drives.length === 0) return "unknown";
  return drives.reduce(
    (worst, drive) =>
      (VERDICT_RANK[drive.verdict] ?? 3) < (VERDICT_RANK[worst] ?? 3) ? drive.verdict : worst,
    "healthy",
  );
}

function verdictText(verdict) {
  switch (verdict) {
    case "healthy":
      return "healthy";
    case "warning":
      return "warning";
    case "critical":
      return "critical";
    case "not_computed":
      return "not computed";
    default:
      return "unknown";
  }
}

function renderCards(scan) {
  els.cards.replaceChildren(...scan.drives.map(cardFor));
  els.empty.hidden = scan.drives.length > 0;
}

function cardFor(drive) {
  const warnings = drive.warnings.filter((note) => note.level !== "info").length;
  // An <article> with a stretched Details button: the whole card is clickable,
  // while the description list and metrics stay valid block content.
  return h(
    "article",
    { class: "card", dataset: { verdict: drive.verdict } },
    h(
      "div",
      { class: "card-head" },
      h(
        "div",
        {},
        h("span", { class: "card-model", text: drive.model }),
        h("span", {
          class: "card-sub",
          text: `${drive.bus.toUpperCase()} · ${drive.capacity_label} · ${drive.media}`,
        }),
        h(
          "div",
          { class: "card-chips" },
          h("span", { class: "chip", text: drive.os_path }),
          drive.has_error ? h("span", { class: "chip", dataset: { tone: "crit" }, text: "read error" }) : null,
          warnings > 0
            ? h("span", {
                class: "chip",
                dataset: { tone: "warn" },
                text: countLabel(warnings, "warning"),
              })
            : null,
        ),
      ),
      ring(drive.health, drive.verdict),
    ),
    h(
      "dl",
      { class: "metrics" },
      metric("Performance", percentLabel(drive.performance)),
      metric("Temp", drive.temperature_label),
      metric("Power-on", drive.power_on_label),
      metric("Est. life", drive.lifetime_label),
    ),
    h(
      "div",
      { class: "card-foot" },
      h("span", { class: "verdict", dataset: { verdict: drive.verdict }, text: verdictText(drive.verdict) }),
      h("span", { text: countLabel(drive.attributes.length, "SMART attribute") }),
      h("button", {
        class: "card-open",
        type: "button",
        "aria-label": `Open details for ${drive.model}`,
        text: "Details",
        onclick: () => openDetail(drive.id),
      }),
    ),
  );
}

function percentLabel(value) {
  return typeof value === "number" ? `${value}%` : "n/a";
}

/// One metric inside a `<dl class="metrics">`; a `div` may wrap dt/dd, a `dl`
/// may not nest, which is why the container is always the list element.
function metric(label, value) {
  return h(
    "div",
    { class: "metric" },
    h("dt", { text: label }),
    h("dd", { text: value }),
  );
}

function ring(score, verdict) {
  const size = 78;
  const radius = size / 2 - 5;
  const circumference = 2 * Math.PI * radius;
  const value = typeof score === "number" ? Math.min(100, Math.max(0, score)) : 0;
  const offset = circumference - (value / 100) * circumference;

  const root = svg("svg", {
    viewBox: `0 0 ${size} ${size}`,
    role: "img",
    "aria-label":
      typeof score === "number" ? `Health ${score} percent` : "Health not available",
  });
  root.append(
    svg("circle", { class: "ring-track", cx: size / 2, cy: size / 2, r: radius }),
    svg("circle", {
      class: "ring-value",
      cx: size / 2,
      cy: size / 2,
      r: radius,
      "stroke-dasharray": `${circumference} ${circumference}`,
      "stroke-dashoffset": String(offset),
    }),
  );

  return h(
    "div",
    { class: "ring", dataset: { verdict } },
    root,
    h(
      "span",
      { class: "ring-label" },
      typeof score === "number" ? `${score}%` : "n/a",
      h("small", { text: "health" }),
    ),
  );
}

// ------------------------------------------------------------------ detail

function openDetail(id) {
  const drive = state.scan?.drives.find((entry) => entry.id === id);
  if (!drive) return;
  state.selectedId = id;
  state.tab = "overview";
  renderDetail(drive);
  els.detail.showModal();
}

function renderDetail(drive) {
  const shell = h("div", { class: "detail-shell" });

  shell.append(
    h(
      "header",
      { class: "detail-head" },
      h(
        "div",
        {},
        h("p", {
          class: "detail-eyebrow",
          text: `${drive.bus.toUpperCase()} · ${drive.media} · ${drive.capacity_label}`,
        }),
        h("h2", { id: "detail-model", text: drive.model }),
        h("p", { class: "detail-path mono", text: `${drive.os_path} · ${drive.id}` }),
      ),
      h("button", {
        class: "btn btn-quiet detail-close",
        type: "button",
        "aria-label": "Close details",
        text: "✕",
        onclick: () => els.detail.close(),
      }),
    ),
    h(
      "dl",
      { class: "detail-metrics" },
      metric("Health", percentLabel(drive.health)),
      metric("Performance", percentLabel(drive.performance)),
      metric("Temperature", drive.temperature_label),
      metric("Power-on", drive.power_on_label),
      metric("Estimated life", drive.lifetime_label),
    ),
  );

  const panelHost = h("div", { class: "tab-panels" });
  const tabList = h("nav", { class: "tabs", role: "tablist", "aria-label": "Drive details" });

  const select = (id, focus = false) => {
    state.tab = id;
    for (const button of tabList.querySelectorAll('[role="tab"]')) {
      const active = button.dataset.tab === id;
      button.setAttribute("aria-selected", active ? "true" : "false");
      button.tabIndex = active ? 0 : -1;
      if (active && focus) button.focus();
    }
    panelHost.replaceChildren(panelFor(id, drive));
  };

  for (const tab of TABS) {
    const button = h("button", {
      type: "button",
      role: "tab",
      id: `tab-${tab.id}`,
      dataset: { tab: tab.id },
      "aria-controls": `panel-${tab.id}`,
      "aria-selected": "false",
      tabIndex: -1,
      text: tab.label,
      onclick: () => select(tab.id),
    });
    button.addEventListener("keydown", (event) => {
      const index = TABS.findIndex((entry) => entry.id === tab.id);
      if (event.key === "ArrowRight" || event.key === "ArrowLeft") {
        event.preventDefault();
        const delta = event.key === "ArrowRight" ? 1 : -1;
        const next = TABS[(index + delta + TABS.length) % TABS.length];
        select(next.id, true);
      }
    });
    tabList.append(button);
  }

  shell.append(tabList, panelHost);
  els.detail.replaceChildren(shell);
  select(state.tab);
}

function panelFor(id, drive) {
  const panel = h("section", {
    class: "tab-panel",
    role: "tabpanel",
    id: `panel-${id}`,
    "aria-labelledby": `tab-${id}`,
    tabIndex: 0,
  });

  if (id === "overview") {
    panel.append(
      h(
        "div",
        { class: "grid-2" },
        factsCard("Identity", [
          ["Model", drive.model],
          ["Serial", drive.serial ?? "—"],
          ["Firmware", drive.firmware ?? "—"],
          ["Bus", drive.bus.toUpperCase()],
          ["Capacity", drive.capacity_label],
          ["Media", drive.media],
        ]),
        factsCard("Health", [
          ["Score", percentLabel(drive.health)],
          ["Verdict", verdictText(drive.verdict)],
          ["Attributes", String(drive.attributes.length)],
        ]),
        factsCard("Life", [
          ["Power-on", drive.power_on_label],
          ["Remaining", drive.lifetime_label],
          ["Basis", drive.lifetime_basis ?? "—"],
        ]),
        factsCard("Temperature", [
          ["Current", drive.temperature_label],
          ["Source", drive.temperature_source ?? "—"],
        ]),
      ),
      h("h3", { class: "section-title", text: "Health contributors" }),
      contributorList(drive.contributors),
      h("h3", { class: "section-title", text: "Performance components" }),
      contributorList(drive.performance_components),
    );
    return panel;
  }

  if (id === "smart") {
    panel.append(smartTable(drive));
    return panel;
  }

  panel.append(...notesSections(drive));
  return panel;
}

/// Warnings, then the per-area notes. The engine routes one sentence into
/// several lists (a temperature note is also a warning), so each text is shown
/// once: warnings come first, and a note already seen above is not repeated.
/// The engine emits these strings itself, so an exact match is the whole rule.
function notesSections(drive) {
  const seen = new Set(drive.warnings.map((warning) => warning.message));
  const firstTime = (note) => {
    if (seen.has(note)) return false;
    seen.add(note);
    return true;
  };

  const sections = [
    ["Health notes", drive.health_notes],
    ["Performance notes", drive.performance_notes],
    ["Temperature notes", drive.temperature_notes],
  ];

  return [
    h("h3", { class: "section-title", text: "Warnings" }),
    noteList(drive.warnings),
    ...sections.flatMap(([title, notes]) => [
      h("h3", { class: "section-title", text: title }),
      plainNotes(notes.filter(firstTime)),
    ]),
  ];
}

function factsCard(title, pairs) {
  return h(
    "div",
    { class: "fact-card" },
    h("h3", { text: title }),
    h(
      "dl",
      { class: "facts" },
      ...pairs.flatMap(([key, value]) => [
        h("dt", { text: key }),
        h("dd", { text: value === "" ? "—" : value }),
      ]),
    ),
  );
}

function contributorList(items) {
  if (items.length === 0) {
    return h("p", { class: "muted", text: "The engine recorded no contributors for this drive." });
  }
  return h(
    "ul",
    { class: "note-list" },
    ...items.map((item) =>
      h(
        "li",
        {},
        h("span", { class: "note-level", text: item.weight == null ? "input" : `${Math.round(item.weight * 100)}%` }),
        h(
          "div",
          {},
          h("span", { text: `${item.key} = ${item.value}` }),
          h("span", { class: "note-code", text: item.detail }),
        ),
      ),
    ),
  );
}

function noteList(notes) {
  if (notes.length === 0) {
    return h("p", { class: "muted", text: "No warnings for this drive." });
  }
  return h(
    "ul",
    { class: "note-list" },
    ...notes.map((note) =>
      h(
        "li",
        { dataset: { level: note.level } },
        h("span", { class: "note-level", text: note.level }),
        h(
          "div",
          {},
          h("span", { text: note.message }),
          h("span", { class: "note-code", text: note.code }),
        ),
      ),
    ),
  );
}

function plainNotes(notes) {
  if (notes.length === 0) {
    return h("p", { class: "muted", text: "None." });
  }
  return h(
    "ul",
    { class: "note-list" },
    ...notes.map((note) =>
      h("li", {}, h("span", { class: "note-level", text: "note" }), h("div", {}, h("span", { text: note }))),
    ),
  );
}

/// `ok`, `pre_fail`, `failing`, `unknown`; the flag suffix only adds
/// information when the attribute is otherwise fine.
function statusText(attribute) {
  const label = attribute.status === "pre_fail" ? "pre-fail" : attribute.status;
  if (attribute.status === "ok" && attribute.pre_failure) return "ok · pre-fail flag";
  return label;
}

function smartTable(drive) {
  if (drive.attributes.length === 0) {
    return h("p", {
      class: "muted",
      text: "No SMART table: the drive did not return one (see Notes for the refusing request).",
    });
  }

  const head = h(
    "tr",
    {},
    h("th", { scope: "col", class: "num", text: "ID" }),
    h("th", { scope: "col", text: "Attribute" }),
    h("th", { scope: "col", text: "Class" }),
    h("th", { scope: "col", class: "num", text: "Value" }),
    h("th", { scope: "col", class: "num", text: "Worst" }),
    h("th", { scope: "col", class: "num", text: "Thresh" }),
    h("th", { scope: "col", class: "num", text: "Raw" }),
    h("th", { scope: "col", text: "Status" }),
  );

  const rows = drive.attributes.map((attribute) =>
    h(
      "tr",
      {},
      h("td", { class: "num", text: attribute.id }),
      h("td", { class: "attr-name", text: attribute.name }),
      h("td", { text: attribute.class }),
      h("td", { class: "num", text: attribute.current }),
      h("td", { class: "num", text: attribute.worst }),
      h("td", { class: "num", text: attribute.threshold }),
      h("td", { class: "num", title: attribute.raw_hex, text: String(attribute.raw) }),
      h(
        "td",
        {},
        h("span", {
          class: "pill",
          dataset: { status: attribute.status },
          text: statusText(attribute),
        }),
      ),
    ),
  );

  const table = h(
    "table",
    {},
    h("caption", {
      text: `${countLabel(drive.attributes.length, "attribute")} as reported by the drive · raw values in decimal (hover for hex)`,
    }),
    h("thead", {}, head),
    h("tbody", {}, ...rows),
  );

  return h("div", { class: "table-wrap" }, table);
}

// -------------------------------------------------------------------- boot

function boot() {
  applyTheme(storedTheme());

  els.theme.addEventListener("click", () => {
    applyTheme(resolvedTheme() === "dark" ? "light" : "dark");
  });

  els.profile.addEventListener("change", () => {
    state.profile = els.profile.value;
    if (state.scan) runScan();
  });

  els.scan.addEventListener("click", () => runScan());

  els.captureForm.addEventListener("submit", (event) => {
    event.preventDefault();
    loadCapture(els.capturePath.value.trim());
  });

  els.detail.addEventListener("close", () => {
    state.selectedId = null;
  });

  wireDropZone();

  if (!core?.invoke) {
    setStatus("preview mode — no desktop bridge", "error");
    showNotice(
      "info",
      "This page is open outside the desktop shell, so it cannot read hardware. Start it with `cargo run -p hds-gui` for live data.",
    );
    return;
  }

  runScan();
}

function wireDropZone() {
  const webview = globalThis.__TAURI__?.webview?.getCurrentWebview?.();
  if (!webview?.onDragDropEvent) return;
  webview.onDragDropEvent((event) => {
    const payload = event?.payload;
    if (payload?.type === "drop" && Array.isArray(payload.paths) && payload.paths.length > 0) {
      loadCapture(payload.paths[0]);
    }
  });
}

boot();
