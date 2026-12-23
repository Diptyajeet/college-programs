/* The page: shows the programs, keeps the student's code, runs and checks it. */
(function () {
  "use strict";
  const $ = (id) => document.getElementById(id);
  const LANGUAGES = { C: "C", CPP: "C++", Python: "Python" };
  const MODES = { C: "text/x-csrc", CPP: "text/x-c++src", Python: "python" };

  if (!window.DATA || !window.CodeMirror) {
    document.querySelector("main").textContent = window.DATA
      ? "The editor could not load. Check your internet and open the page again."
      : "programs.js is missing. Run: python website/build.py";
    return;
  }

  // ---------- Saved in this browser only ----------
  const KEY = "college-programs";
  let saved = { code: {}, marks: {} };
  try {
    saved = Object.assign(saved, JSON.parse(localStorage.getItem(KEY)));
  } catch (e) { /* nothing saved yet */ }
  function save() {
    try {
      localStorage.setItem(KEY, JSON.stringify(saved));
    } catch (e) { /* private window: the page still works */ }
  }

  let language = saved.language in LANGUAGES ? saved.language : "C";
  let program = DATA.programs[0];
  let hidden = false, busy = false, loading = false;
  let marked = [];
  const slot = () => language + "/" + program.id;
  const book = () => program.languages[language];

  function make(tag, className, text) {
    const e = document.createElement(tag);
    if (className) e.className = className;
    if (text !== undefined) e.textContent = text;
    return e;
  }
  function press(box, name, value) {
    box.querySelectorAll("button").forEach((b) => b.setAttribute("aria-pressed", String(b.dataset[name] === value)));
  }

  // ---------- Editors ----------
  const common = { lineNumbers: true, indentUnit: 4, tabSize: 4, matchBrackets: true };
  const viewer = CodeMirror($("book"), Object.assign({}, common, { readOnly: true, cursorBlinkRate: -1 }));
  const editor = CodeMirror($("mine"), Object.assign({}, common, {
    autoCloseBrackets: true,
    extraKeys: {
      Tab: (cm) => (cm.somethingSelected() ? cm.indentSelection("add") : cm.replaceSelection("    ")),
      "Shift-Tab": "indentLess",
      "Ctrl-Enter": () => run(), "Cmd-Enter": () => run(),
    },
  }));
  viewer.getInputField().setAttribute("aria-label", "The program, read only");
  editor.getInputField().setAttribute("aria-label", "Your code");
  editor.on("change", () => {
    clearProblems();
    if (loading) return;
    saved.code[slot()] = editor.getValue();
    save();
  });

  function clearProblems() {
    marked.forEach((h) => editor.removeLineClass(h, "background", "problem"));
    marked = [];
  }
  function showProblems(lines) {
    clearProblems();
    lines.filter((n) => n > 0 && n <= editor.lineCount()).forEach((n) => {
      marked.push(editor.addLineClass(n - 1, "background", "problem"));
    });
  }

  // ---------- List of programs ----------
  function drawList() {
    const words = $("search").value.toLowerCase().split(/\s+/).filter(Boolean);
    const list = $("list");
    list.textContent = "";
    for (const section of DATA.sections) {
      const items = DATA.programs.filter((p) => {
        const v = p.section === section.id && p.languages[language];
        return v && words.every((w) => (v.title + " " + v.idea + " " + p.id).toLowerCase().includes(w));
      });
      if (!items.length) continue;
      const box = make("details");
      box.open = words.length > 0 || section.id === program.section;
      box.append(make("summary", "", section.title));
      for (const p of items) {
        const b = make("button");
        const m = saved.marks[language + "/" + p.id];
        b.append(make("span", "no", p.number), make("span", "name", p.languages[language].title));
        if (m) {
          const mark = make("span", "mark", (m.star ? "★ " : "") + m.best);
          mark.title = `Best marks: ${m.best} of 100` + (m.star ? ", written from memory" : "");
          b.append(mark);
        }
        if (p === program) b.setAttribute("aria-current", "true");
        b.onclick = () => {
          open(p);
          closeMenu();
        };
        box.append(b);
      }
      list.append(box);
    }
    if (!list.children.length) list.append(make("p", "empty", "No program found."));

    const all = DATA.programs.filter((p) => p.languages[language]);
    const done = all.map((p) => saved.marks[language + "/" + p.id]).filter(Boolean);
    const average = done.length ? Math.round(done.reduce((s, m) => s + m.best, 0) / done.length) : 0;
    $("progress").textContent = done.length
      ? `${LANGUAGES[language]}: ${done.length} of ${all.length} checked, average ${average}`
      : `${LANGUAGES[language]}: ${all.length} programs`;
  }

  // ---------- Opening a program ----------
  function open(p, newLanguage) {
    if (newLanguage) language = newLanguage;
    program = p;
    if (!book()) {      // this program does not exist in this language
      program = DATA.programs.find((x) => x.section === p.section && x.languages[language]) || DATA.programs[0];
    }
    saved.language = language;
    saved.last = program.id;
    save();
    const v = book();
    history.replaceState(null, "", "#" + slot());
    document.title = `${v.title} (${LANGUAGES[language]})`;
    $("title").textContent = v.title;
    $("idea").textContent = v.idea;
    $("time").textContent = v.time ? "Time: " + v.time : "";
    press($("languages"), "language", language);

    viewer.setOption("mode", MODES[language]);
    viewer.setValue(v.code);
    const box = $("expected");
    box.textContent = "";
    v.tests.slice(0, 1).forEach((t) => {
      if (t.input) box.append(make("h2", "", "The user types"), make("pre", "", t.input.trim()));
      box.append(make("h2", "", "The program prints"), make("pre", "", t.output));
    });

    for (const o of $("starter").options) {
      const code = ["gaps", "functions"].includes(o.value) ? Teacher.starter(o.value, v.code, language) : "x";
      o.hidden = o.disabled = !code;
    }
    loading = true;
    editor.setOption("mode", MODES[language]);
    editor.setValue(slot() in saved.code ? saved.code[slot()] : Teacher.starter("empty", v.code, language));
    editor.clearHistory();
    loading = false;

    $("input").value = v.tests[0].input.replace(/\n$/, "");
    $("inputBox").hidden = !v.tests[0].input;
    $("output").textContent = v.cannotRun
      ? "This program uses the network, and the online compiler does not allow that. Run it on your own computer."
      : "Press Run to see what your program prints.";
    $("status").textContent = "";
    $("reportTab").textContent = "";
    const m = saved.marks[slot()];
    $("reportTab").append(make("p", "note", m
      ? `Best marks so far: ${m.best} of 100, in ${m.tries} ${m.tries === 1 ? "try" : "tries"}. Press "Check my code" to try again.`
      : 'Write the program, then press "Check my code".'));
    bookTab("code");
    deskTab("run");
    setHidden(false);
    setBusy(false);
    drawList();
  }

  function bookTab(name) {
    press($("bookTabs"), "tab", name);
    $("book").hidden = name !== "code" || hidden;
    $("hidden").hidden = name !== "code" || !hidden;
    $("expected").hidden = name !== "output";
    viewer.refresh();
  }
  function deskTab(name) {
    press($("deskTabs"), "tab", name);
    $("runTab").hidden = name !== "run";
    $("reportTab").hidden = name !== "report";
    document.querySelector(".pane.write").classList.toggle("reading", name === "report");
    editor.refresh();
  }
  function setHidden(value) {
    hidden = value;
    $("hide").textContent = hidden ? "Show the code" : "Hide the code";
    bookTab("code");
  }
  function view(name) {
    $("columns").dataset.view = name;
    press($("views"), "view", name);
    viewer.refresh();
    editor.refresh();
  }

  // ---------- Run and check ----------
  function setBusy(value) {
    busy = value;
    $("run").disabled = $("check").disabled = busy || !!book().cannotRun;
  }

  /* Does the work, but shows nothing if the student opened another program meanwhile */
  async function work(message, job, show) {
    if (busy || book().cannotRun) return;
    const here = slot();
    setBusy(true);
    $("status").textContent = message;
    try {
      const result = await job();
      if (slot() !== here) return;
      $("status").textContent = "";
      show(result);
    } catch (e) {
      if (slot() !== here) return;
      $("status").textContent = "";
      deskTab("run");
      $("output").textContent = e.message;
    } finally {
      if (slot() === here) setBusy(false);
    }
  }

  function run() {
    deskTab("run");
    const input = $("input").value;
    work("Running…", () => runCode(language, editor.getValue(), input && input + "\n", false), (r) => {
      let text = r.built ? r.out : r.buildText.trim();
      if (r.built && r.err) text += "\n" + r.err;
      if (r.stopped) text += "\n\nThe program did not stop, so it was closed.";
      else if (r.built && r.code) text += `\n\nThe program ended with code ${r.code}.`;
      $("output").textContent = text.trim() || "The program printed nothing.";
      showProblems(r.errors.map((e) => e.line));
    });
  }

  function check() {
    const code = editor.getValue(), fromMemory = hidden, v = book();
    deskTab("report");
    work("The teacher is checking…", () => Teacher.judge(language, code, v, runCode), (r) => {
      const old = saved.marks[slot()];
      const star = fromMemory && r.marks >= 80;
      saved.marks[slot()] = {
        best: Math.max(r.marks, old ? old.best : 0), last: r.marks,
        tries: (old ? old.tries : 0) + 1, star: star || !!(old && old.star),
      };
      save();
      drawReport(r, old, fromMemory, star);
      showProblems(r.improve.map((x) => x.line));
      drawList();
    });
  }

  function remarks(title, items, className) {
    const box = document.createDocumentFragment();
    if (!items.length) return box;
    const list = make("ul", "remarks " + className);
    items.forEach((x) => {
      const li = make("li", "", typeof x === "string" ? x : x.text + " ");
      if (x.line) {
        const b = make("button", "", "Go to line " + x.line);
        b.onclick = () => {
          view("write");
          editor.focus();
          editor.setCursor(x.line - 1, 0);
          editor.scrollIntoView(null, 80);
        };
        li.append(b);
      }
      list.append(li);
    });
    box.append(make("h2", "", title), list);
    return box;
  }

  function drawReport(r, old, fromMemory, star) {
    const tab = $("reportTab");
    tab.textContent = "";

    const sheet = make("div", "sheet"), score = make("div", "score"), words = make("div");
    score.setAttribute("role", "img");
    score.setAttribute("aria-label", `${r.marks} marks out of 100, grade ${r.grade}`);
    score.append(make("b", "", String(r.marks)), make("span", "", "out of 100"));
    words.append(make("p", "verdict", `${r.grade}. ${r.verdict}`));
    const special = [];
    if (old && r.marks > old.last) special.push(`${r.marks - old.last} marks more than last time.`);
    else if (old && r.marks < old.last) special.push(`${old.last - r.marks} marks less than last time. Your best is ${old.best}.`);
    if (star) special.push("★ Written from memory!");
    else if (r.same && !fromMemory) special.push("This is the same as the given program. Now press \"Hide the code\" and write it from memory.");
    else if (r.marks >= 80 && !fromMemory) special.push("Next step: hide the code and write it from memory for a star.");
    words.append(make("p", "", special.join(" ")));
    sheet.append(score, words);

    const parts = make("div", "parts");
    r.parts.forEach((p) => {
      const track = make("span", "track"), fill = make("i");
      fill.style.width = (p.marks / p.out) * 100 + "%";
      track.append(fill);
      parts.append(make("span", "", p.name), track, make("span", "value", `${p.marks} / ${p.out}`));
    });
    tab.append(sheet, remarks("What to improve", r.improve, "fix"), remarks("What is good", r.good, "good"),
      make("h2", "", "Marks"), parts);

    if (r.comparison && r.comparison.some((x) => x.mark < 1)) {
      const box = make("div", "compare"), table = make("table"), head = make("tr");
      head.append(make("th", "", "It should print"), make("th", "", "You print"));
      table.append(head);
      r.comparison.slice(0, 200).forEach((x) => {
        const row = make("tr", x.mark === 1 ? "right" : x.mark > 0 ? "near" : "wrong");
        [x.want, x.got].forEach((t) => {
          const td = make("td");
          td.append(t === undefined ? make("em", "", "nothing") : t);
          row.append(td);
        });
        table.append(row);
      });
      box.append(table);
      tab.append(make("h2", "", "Your output, line by line"), box);
    } else if (!r.comparison && r.output.trim()) {
      tab.append(make("h2", "", "Message from the compiler"), make("pre", "text", r.output.trim()));
    }
    tab.parentElement.scrollTop = 0;
  }

  // ---------- Buttons ----------
  function closeMenu() {
    $("sidebar").classList.remove("open");
    $("menu").setAttribute("aria-expanded", "false");
  }
  $("menu").onclick = () => $("menu").setAttribute("aria-expanded", String($("sidebar").classList.toggle("open")));
  document.addEventListener("keydown", (e) => { if (e.key === "Escape") closeMenu(); });
  document.querySelector("main").addEventListener("click", closeMenu);
  $("search").oninput = drawList;
  $("languages").onclick = (e) => { if (e.target.dataset.language) open(program, e.target.dataset.language); };
  $("bookTabs").onclick = (e) => { if (e.target.dataset.tab) bookTab(e.target.dataset.tab); };
  $("deskTabs").onclick = (e) => { if (e.target.dataset.tab) deskTab(e.target.dataset.tab); };
  $("views").onclick = (e) => { if (e.target.dataset.view) view(e.target.dataset.view); };
  $("hide").onclick = () => setHidden(!hidden);
  $("show").onclick = () => setHidden(false);
  $("run").onclick = run;
  $("check").onclick = check;
  $("starter").onchange = () => {
    const level = $("starter").value;
    $("starter").value = "";
    if (!level) return;
    const written = saved.code[slot()];
    if (written && written.trim() && !confirm("This replaces the code you wrote for this program. Continue?")) return;
    editor.setValue(Teacher.starter(level, book().code, language));
    if (level !== "empty") setHidden(true);
    editor.focus();
  };

  function theme(name) {
    document.documentElement.dataset.theme = name;
  }
  theme(saved.theme || (matchMedia("(prefers-color-scheme: dark)").matches ? "dark" : "light"));
  $("theme").onclick = () => {
    saved.theme = document.documentElement.dataset.theme === "dark" ? "light" : "dark";
    theme(saved.theme);
    save();
  };

  function openLink() {
    const [name, ...rest] = decodeURIComponent(location.hash.slice(1)).split("/");
    const p = DATA.programs.find((x) => x.id === rest.join("/"));
    if (p && name in LANGUAGES) open(p, name);
    else open(DATA.programs.find((x) => x.id === saved.last) || DATA.programs[0]);
  }
  window.addEventListener("hashchange", openLink);
  view("read");
  openLink();
})();
