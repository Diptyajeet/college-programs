/* The page: shows the programs, keeps the student's code, runs and checks it. */
(function () {
  "use strict";
  const $ = (id) => document.getElementById(id);
  const LANGUAGES = { C: "C", CPP: "C++", Python: "Python" };
  const MODES = { C: "text/x-csrc", CPP: "text/x-c++src", Python: "python" };
  const PASS = 80;        // marks needed for a star

  if (!window.DATA || !window.CodeMirror) {
    $("home").hidden = false;
    $("home").textContent = window.DATA
      ? "The editor could not load. Check your internet and open the page again."
      : "programs.js is missing. Run: python website/build.py";
    return;
  }

  // ---------- Saved in this browser only ----------
  const KEY = "college-programs";
  let saved = { code: {}, marks: {}, days: [] };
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
  let place = "";             // "home" or "practice"
  let hidden = false, busy = false, loading = false;
  let marked = [];
  const link = (l, p) => l + "/" + p.id;
  const slot = () => link(language, program);
  const book = () => program.languages[language];
  const inLanguage = (l) => DATA.programs.filter((p) => p.languages[l]);

  function make(tag, className, text) {
    const e = document.createElement(tag);
    if (className) e.className = className;
    if (text !== undefined) e.textContent = text;
    return e;
  }

  // ---------- Motion ----------
  const calm = () => document.hidden || matchMedia("(prefers-reduced-motion: reduce)").matches;

  /* Changes the page smoothly. "from" is what the user clicked: it flies to the title. */
  function smoothly(change, from) {
    if (!place || !document.startViewTransition || calm()) {      // the first page opens at once
      change();
      return Promise.resolve();
    }
    const title = $("title");
    let done = false;
    const once = () => {
      if (!done) change();
      done = true;
    };
    setTimeout(once, 300);      // the page must open even if the browser is too busy to animate
    if (from) from.style.viewTransitionName = "program";
    const t = document.startViewTransition(() => {
      if (from) from.style.viewTransitionName = "";
      once();
      if (from) title.style.viewTransitionName = "program";
    });
    t.ready.catch(() => {});
    return t.finished.catch(() => {}).then(() => { title.style.viewTransitionName = ""; });
  }

  /* The coloured block that slides under the chosen button */
  function slideThumb(box) {
    const on = box.querySelector('[aria-pressed="true"]'), thumb = box.querySelector(".thumb");
    if (!on || !on.offsetWidth) return;
    thumb.style.width = on.offsetWidth + "px";
    thumb.style.transform = `translateX(${on.offsetLeft}px)`;
  }
  function press(box, name, value) {
    box.querySelectorAll("button").forEach((b) => b.setAttribute("aria-pressed", String(b.dataset[name] === value)));
    slideThumb(box);
  }
  const watcher = new ResizeObserver((list) => list.forEach((x) => slideThumb(x.target)));
  document.querySelectorAll(".segments").forEach((box) => watcher.observe(box));

  /* Marks inside a red circle that draws itself, while the number counts up */
  function drawScore(box, marks, from) {
    const NS = "http://www.w3.org/2000/svg";
    const svg = document.createElementNS(NS, "svg"), path = document.createElementNS(NS, "path");
    svg.setAttribute("viewBox", "0 0 116 104");
    path.setAttribute("d", "M72 7C34 1 7 20 7 51c0 30 24 47 54 46 31-1 49-20 48-46C108 24 84 5 46 11");
    path.setAttribute("pathLength", "1");
    svg.append(path);
    const number = make("b", "", String(marks));
    box.textContent = "";
    box.setAttribute("role", "img");
    box.setAttribute("aria-label", `${marks} marks out of 100`);
    box.append(svg, number, make("span", "", "out of 100"));
    if (calm()) return;
    const start = performance.now(), first = from || 0;
    const step = (now) => {
      const t = Math.min(1, Math.max(0, now - start) / 850);
      number.textContent = String(Math.round(first + (marks - first) * (1 - Math.pow(1 - t, 3))));
      if (t < 1 && number.isConnected) requestAnimationFrame(step);
    };
    requestAnimationFrame(step);
    setTimeout(() => { number.textContent = String(marks); }, 1000);
  }

  function celebrate(from) {
    if (calm()) return;
    const r = from.getBoundingClientRect();
    for (let i = 0; i < 16; i++) {
      const s = make("span", "spark", i % 3 ? "★" : "✓");
      s.style.left = r.left + r.width / 2 + "px";
      s.style.top = r.top + r.height / 2 + "px";
      document.body.append(s);
      const angle = (i / 16) * Math.PI * 2, far = 80 + Math.random() * 90;
      s.animate([
        { transform: "translate(-50%, -50%) scale(.3)", opacity: 1 },
        { transform: `translate(${Math.cos(angle) * far}px, ${Math.sin(angle) * far - 30}px) rotate(${Math.random() * 300}deg)`, opacity: 0 },
      ], { duration: 900 + Math.random() * 400, easing: "cubic-bezier(.1, .8, .3, 1)" }).finished.finally(() => s.remove());
    }
  }

  // ---------- Editors ----------
  const WORDS = {
    C: "break case char const continue default double else enum float for free if include int long malloc printf return scanf sizeof static stdio.h stdlib.h strcmp strcpy string.h strlen struct switch typedef union unsigned void while NULL",
    CPP: "algorithm auto begin bool break catch char cin class const continue cout default delete double else empty endl false float for if include int iostream long map namespace new nullptr override pair private protected public push_back queue return size sort stack static string struct switch template this throw true try typename using vector virtual void while",
    Python: "and append break class continue def elif else enumerate except False finally for from if import in input int is join lambda len list map max min None not or pass print range return self sorted split str sum True try while with yield",
  };
  function suggest(cm) {
    const at = cm.getCursor(), line = cm.getLine(at.line);
    let start = at.ch;
    while (start && /[\w.]/.test(line[start - 1])) start--;
    if (line.slice(start, at.ch).includes(".")) start = line.lastIndexOf(".", at.ch - 1) + 1;
    const typed = line.slice(start, at.ch);
    const own = cm.getValue().match(/[A-Za-z_]\w{2,}/g) || [];
    const all = [...new Set([...own, ...WORDS[language].split(" ")])];
    const list = all.filter((w) => w !== typed && w.startsWith(typed)).sort((a, b) => a.length - b.length).slice(0, 7);
    return { list, from: CodeMirror.Pos(at.line, start), to: at };
  }
  const HINTS = {
    hint: suggest, completeSingle: false, alignWithWord: true,
    // Enter always makes a new line. Only Tab takes the suggestion.
    customKeys: { Up: (cm, h) => h.moveFocus(-1), Down: (cm, h) => h.moveFocus(1), Tab: (cm, h) => h.pick(), Esc: (cm, h) => h.close() },
  };

  const common = { lineNumbers: true, indentUnit: 4, tabSize: 4, matchBrackets: true };
  const viewer = CodeMirror($("book"), Object.assign({}, common, { readOnly: true, cursorBlinkRate: -1 }));
  const editor = CodeMirror($("mine"), Object.assign({}, common, {
    autoCloseBrackets: true, styleActiveLine: true,
    extraKeys: {
      Tab: (cm) => (cm.somethingSelected() ? cm.indentSelection("add") : cm.replaceSelection("    ")),
      "Shift-Tab": "indentLess", "Ctrl-/": "toggleComment", "Cmd-/": "toggleComment",
      "Ctrl-Enter": () => run(), "Cmd-Enter": () => run(),
      "Shift-Ctrl-Enter": () => check(), "Shift-Cmd-Enter": () => check(),
    },
  }));
  viewer.getInputField().setAttribute("aria-label", "The program, read only");
  editor.getInputField().setAttribute("aria-label", "Your code. Press Escape, then Tab, to leave the editor");
  editor.on("change", () => {
    clearProblems();
    if (loading) return;
    saved.code[slot()] = editor.getValue();
    save();
  });
  editor.on("inputRead", (cm, change) => {
    if (cm.state.completionActive || !/^\w$/.test(change.text[0])) return;
    const token = cm.getTokenAt(cm.getCursor());
    const type = token.type || "";
    if (/comment|string|number/.test(type) || !/[A-Za-z_]\w$/.test(token.string)) return;
    cm.showHint(HINTS);
  });
  // Escape lets keyboard users leave the editor with Tab
  let leaving = false;
  editor.on("keydown", (cm, e) => {
    if (e.key === "Escape") leaving = true;
    else if (e.key === "Tab" && leaving) {
      leaving = false;
      e.codemirrorIgnore = true;
    } else if (e.key !== "Shift") leaving = false;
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
  function refresh() {
    viewer.refresh();
    editor.refresh();
  }

  // ---------- Resizing the panels ----------
  function splitter(bar, name, vertical, low, high, first) {
    const box = $("columns");
    let value = (saved.sizes && saved.sizes[name]) || first;
    const set = (v) => {
      value = Math.min(high, Math.max(low, v));
      box.style.setProperty(name, value + "%");
      bar.setAttribute("aria-valuenow", Math.round(value));
    };
    const keep = () => {
      saved.sizes = Object.assign({}, saved.sizes, { [name]: value });
      save();
      refresh();
    };
    bar.setAttribute("aria-valuemin", low);
    bar.setAttribute("aria-valuemax", high);
    set(value);
    bar.onpointerdown = (e) => {
      bar.setPointerCapture(e.pointerId);
      bar.classList.add("dragging");
      e.preventDefault();
    };
    bar.onpointermove = (e) => {
      if (!bar.classList.contains("dragging")) return;
      const r = (vertical ? box : bar.parentElement).getBoundingClientRect();
      set(vertical ? ((e.clientX - r.left) / r.width) * 100 : ((r.bottom - e.clientY) / r.height) * 100);
    };
    bar.onpointerup = bar.onpointercancel = () => {
      bar.classList.remove("dragging");
      keep();
    };
    bar.onkeydown = (e) => {
      const move = { ArrowLeft: -3, ArrowRight: 3, ArrowUp: 3, ArrowDown: -3 }[e.key];
      if (!move) return;
      e.preventDefault();
      set(value + move);
      keep();
    };
  }
  splitter($("splitX"), "--left", true, 22, 75, 48);
  splitter($("splitY"), "--desk-size", false, 18, 75, 40);

  // ---------- Home ----------
  const dayName = (d) => `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`;
  function streak() {
    const day = new Date();
    let count = 0;
    if (!saved.days.includes(dayName(day))) day.setDate(day.getDate() - 1);     // today can still come
    while (saved.days.includes(dayName(day))) {
      count++;
      day.setDate(day.getDate() - 1);
    }
    return count;
  }

  function drawHome() {
    const all = inLanguage(language);
    const done = all.map((p) => saved.marks[link(language, p)]).filter(Boolean);
    const average = done.length ? Math.round(done.reduce((s, m) => s + m.best, 0) / done.length) : 0;
    $("mapTitle").textContent = `All ${all.length} programs in ${LANGUAGES[language]}`;
    const stats = $("stats");
    stats.textContent = "";
    if (done.length) {
      const days = streak();
      [["Checked", done.length], ["Average marks", average], ["Stars", done.filter((m) => m.star).length],
        ["Days in a row", days]].forEach(([name, value]) => {
        const d = make("div");
        d.append(make("dt", "", name), make("dd", "", String(value)));
        stats.append(d);
      });
    }

    const rows = $("mapRows"), text = $("mapText");
    const help = done.length ? "The stronger the colour, the better your marks." : "Pick any number to start. It gets its colour from your marks.";
    text.textContent = help;
    rows.textContent = "";
    for (const section of DATA.sections) {
      const items = all.filter((p) => p.section === section.id);
      if (!items.length) continue;
      const row = make("div", "row"), cells = make("div", "cells");
      for (const p of items) {
        const m = saved.marks[link(language, p)], title = p.languages[language].title;
        const a = make("a", m && m.star ? "star" : "", p.number);
        a.href = "#" + link(language, p);
        a.dataset.level = !m ? 0 : m.best < 55 ? 1 : m.best < PASS ? 2 : 3;
        a.setAttribute("aria-label", title + (m ? `, best marks ${m.best}` : ""));
        a.onmouseenter = a.onfocus = () => { text.textContent = title + (m ? `: ${m.best} marks` : ""); };
        a.onmouseleave = a.onblur = () => { text.textContent = help; };
        cells.append(a);
      }
      row.append(make("h3", "", section.title), cells);
      rows.append(row);
    }

    const last = DATA.programs.find((p) => p.id === saved.last && p.languages[language]);
    $("continue").textContent = last ? "Continue: " + last.languages[language].title : "Start with the first program";
    $("continue").onclick = () => go(last || all[0]);
  }

  /* The small example on the home page. The marks are what the real teacher gives. */
  function drawDemo(fixed) {
    $("demo").classList.toggle("fixed", fixed);
    $("bug").textContent = fixed ? "n <= 1" : "n < 1";
    $("bug").disabled = fixed;
    drawScore($("demoScore"), fixed ? 100 : 92, fixed ? 92 : 0);
    const old = $("demoText"), text = make("p", "verdict", fixed ? "Perfect! 1 is not prime." : "Nearly perfect. But what about the number 1?");
    text.id = "demoText";
    old.replaceWith(text);
    if (fixed) celebrate($("demoScore"));
  }
  document.querySelectorAll("#demo pre > span").forEach((line, i) => line.style.setProperty("--n", i));
  $("bug").onclick = () => drawDemo(true);

  // ---------- List of programs ----------
  function drawList() {
    const list = $("list"), top = list.scrollTop;
    list.textContent = "";
    for (const section of DATA.sections) {
      const items = inLanguage(language).filter((p) => p.section === section.id);
      if (!items.length) continue;
      const box = make("details");
      box.open = section.id === program.section;
      box.append(make("summary", "", section.title));
      for (const p of items) {
        const a = make("a"), m = saved.marks[link(language, p)];
        a.href = "#" + link(language, p);
        a.append(make("span", "no", p.number), make("span", "name", p.languages[language].title));
        if (m) {
          const mark = make("span", "mark", (m.star ? "★ " : "") + m.best);
          mark.title = `Best marks: ${m.best} of 100` + (m.star ? ", written from memory" : "");
          a.append(mark);
        }
        if (p === program) a.setAttribute("aria-current", "true");
        box.append(a);
      }
      list.append(box);
    }
    list.scrollTop = top;
    const now = list.querySelector("[aria-current]");
    if (now && place === "practice") now.scrollIntoView({ block: "nearest" });
  }

  // ---------- Opening a program ----------
  function openProgram() {
    const v = book();
    saved.last = program.id;
    save();
    document.title = `${v.title} (${LANGUAGES[language]})`;
    $("title").textContent = v.title;
    $("idea").textContent = v.idea;
    $("time").textContent = v.time ? "Time: " + v.time : "";

    viewer.setOption("mode", MODES[language]);
    viewer.setValue(v.code);
    const box = $("expected");
    box.textContent = "";
    const t = v.tests[0];
    if (t.input) box.append(make("h2", "", "The user types"), make("pre", "", t.input.trim()));
    box.append(make("h2", "", "The program prints"), make("pre", "", t.output));

    for (const o of $("starter").options) {
      const code = ["gaps", "functions"].includes(o.value) ? Teacher.starter(o.value, v.code, language) : "x";
      o.hidden = o.disabled = !code;
    }
    loading = true;
    editor.setOption("mode", MODES[language]);
    editor.setValue(slot() in saved.code ? saved.code[slot()] : Teacher.starter("empty", v.code, language));
    editor.clearHistory();
    loading = false;

    $("input").value = t.input.replace(/\n$/, "");
    $("inputBox").hidden = !t.input;
    $("output").textContent = v.cannotRun
      ? "This program uses the network, and the online compiler does not allow that. Run it on your own computer."
      : "Press Run to see what your program prints.";
    $("status").textContent = "";
    $("reportTab").textContent = "";
    const m = saved.marks[slot()];
    $("reportTab").append(make("p", "note", m
      ? `Best marks so far: ${m.best} of 100, in ${m.tries} ${m.tries === 1 ? "try" : "tries"}. Press "Check my code" to try again.`
      : 'Write the program, then press "Check my code".'));

    const all = inLanguage(language), i = all.indexOf(program);
    $("previous").disabled = i === 0;
    $("next").disabled = i === all.length - 1;
    $("previous").onclick = () => go(all[i - 1]);
    $("next").onclick = () => go(all[i + 1]);

    bookTab("code");
    deskTab("run");
    setHidden(false);
    setBusy(false);
    drawList();
  }

  function bookTab(name) {
    press($("bookTabs"), "tab", name);
    $("book").hidden = $("hidden").hidden = name !== "code";
    $("expected").hidden = name !== "output";
    viewer.refresh();
  }
  function deskTab(name) {
    press($("deskTabs"), "tab", name);
    $("runTab").hidden = name !== "run";
    $("reportTab").hidden = name !== "report";
    document.querySelector(".write").classList.toggle("reading", name === "report");
  }
  document.querySelector(".desk").addEventListener("transitionend", (e) => {
    if (e.propertyName === "flex-basis") editor.refresh();
  });
  function setHidden(value) {
    hidden = value;
    document.querySelector(".read").classList.toggle("veiled", hidden);
    $("book").inert = hidden;
    $("hide").textContent = hidden ? "Show the code" : "Hide the code";
    bookTab("code");
  }
  function view(name) {
    $("columns").dataset.view = name;
    press($("views"), "view", name);
    slideThumb($("bookTabs"));
    slideThumb($("deskTabs"));
    refresh();
  }

  // ---------- Pages ----------
  let clicked = null;
  function go(p, l, from) {
    clicked = from || null;
    const hash = p ? "#" + link(l || language, p) : "#home";
    if (location.hash === hash) show();
    else location.hash = hash;
  }

  function show() {
    let hash = "";
    try {
      hash = decodeURIComponent(location.hash.slice(1));
    } catch (e) { /* a broken link opens the home page */ }
    const [name, ...rest] = hash.split("/");
    const p = name in LANGUAGES && DATA.programs.find((x) => x.id === rest.join("/") && x.languages[name]);
    const target = p ? "practice" : "home", from = clicked;
    clicked = null;
    smoothly(() => {
      if (p) {
        language = name;
        program = p;
      }
      place = target;
      saved.language = language;
      document.documentElement.dataset.language = language;
      $("home").hidden = p;
      $("practice").hidden = !p;
      $("menu").hidden = !p;
      press($("languages"), "language", language);
      if (p) openProgram();
      else {
        document.title = "College Programs: read, practice, get marks";
        drawHome();
      }
      closeMenu();
      scrollTo(0, 0);
      document.querySelectorAll(".segments").forEach(slideThumb);
      refresh();
    }, from).then(() => {
      if (!p && !$("demoScore").firstChild) drawDemo(false);
    });
  }

  function chooseLanguage(l) {
    if (l === language) return;
    if (place === "home") {
      language = saved.language = l;
      save();
      document.documentElement.dataset.language = l;
      press($("languages"), "language", l);
      drawHome();
    } else {      // some programs do not exist in every language
      go(program.languages[l] ? program : inLanguage(l).find((x) => x.section === program.section), l);
    }
  }

  const small = matchMedia("(max-width: 1000px)");
  function closeMenu() {
    if (small.matches) setMenu(false);
  }
  function setMenu(open) {
    $("practice").classList.toggle("wide", !open);
    $("menu").setAttribute("aria-expanded", String(open));
  }
  small.addEventListener("change", () => setMenu(!small.matches));
  setMenu(!small.matches);
  $("sidebar").addEventListener("transitionend", refresh);

  // ---------- Run and check ----------
  function setBusy(value) {
    busy = value;
    $("run").disabled = $("check").disabled = busy || !!book().cannotRun;
    if (!busy) $("check").classList.remove("busy");
  }

  /* Does the work, but shows nothing if the student opened another program meanwhile */
  async function work(message, job, done) {
    if (busy || place !== "practice" || book().cannotRun) return;
    const here = slot();
    setBusy(true);
    $("status").textContent = message;
    try {
      const result = await job();
      if (slot() !== here) return;
      $("status").textContent = "";
      done(result);
      // on a phone the result is below the editor
      if (small.matches) document.querySelector(".desk").scrollIntoView({ behavior: calm() ? "auto" : "smooth", block: "start" });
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
    const input = $("input").value, code = editor.getValue();
    work("Running…", () => {
      deskTab("run");
      return runCode(language, code, input && input + "\n", false);
    }, (r) => {
      let text = r.built ? r.out : r.buildText.trim();
      if (r.built && r.err) text += "\n" + r.err;
      if (r.stopped) text += "\n\nThe program did not stop, so it was closed.";
      else if (r.built && r.code) text += `\n\nThe program ended with code ${r.code}.`;
      $("output").textContent = text.trim() || "The program printed nothing.";
      showProblems(r.errors.map((e) => e.line));
    });
  }

  /* Shows what the teacher is doing now. A step is ticked when its real result is back. */
  function watchTeacher(v) {
    const list = make("ul", "waiting"), others = v.tests.length - 1;
    const step = (text) => {
      const li = make("li", "", text);
      list.append(li);
      return li;
    };
    const first = step("Running your code");
    const memory = language === "Python" ? null : step("Looking for memory mistakes");
    const more = others ? step(`Trying ${others} other ${others === 1 ? "input" : "inputs"}`) : null;
    let left = others;
    $("reportTab").textContent = "";
    $("reportTab").append(list);
    return async (l, code, input, safety) => {
      const r = await runCode(l, code, input, safety);
      if (safety) memory.className = "done";
      else if (input === v.tests[0].input && first.className !== "done") first.className = "done";
      else if (more && --left === 0) more.className = "done";
      return r;
    };
  }

  function check() {
    const code = editor.getValue(), fromMemory = hidden, v = book();
    work("The teacher is checking…", () => {
      $("check").classList.add("busy");
      deskTab("report");
      return Teacher.judge(language, code, v, watchTeacher(v));
    }, (r) => {
      const old = saved.marks[slot()];
      const star = fromMemory && r.marks >= PASS;
      saved.marks[slot()] = {
        best: Math.max(r.marks, old ? old.best : 0), last: r.marks,
        tries: (old ? old.tries : 0) + 1, star: star || !!(old && old.star),
      };
      const today = dayName(new Date());
      if (!saved.days.includes(today)) saved.days = [...saved.days.slice(-400), today];
      save();
      drawReport(r, old, fromMemory, star);
      showProblems(r.improve.map((x) => x.line));
      drawList();
      if (r.marks >= 90 && !(old && old.best >= 90)) celebrate(document.querySelector("#reportTab .score"));
    });
  }

  function remarks(title, items, className) {
    const box = document.createDocumentFragment();
    if (!items.length) return box;
    const list = make("ul", "remarks " + className);
    items.forEach((x, i) => {
      const li = make("li", "", typeof x === "string" ? x : x.text + " ");
      li.style.setProperty("--n", i);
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
    words.append(make("p", "verdict", `${r.grade}. ${r.verdict}`));
    const special = [];
    if (old && r.marks > old.last) special.push(`${r.marks - old.last} marks more than last time.`);
    else if (old && r.marks < old.last) special.push(`${old.last - r.marks} marks less than last time. Your best is ${old.best}.`);
    if (star) special.push("★ Written from memory!");
    else if (r.same && !fromMemory) special.push("This is the same as the given program. Now press \"Hide the code\" and write it from memory.");
    else if (r.marks >= PASS && !fromMemory) special.push("Next step: hide the code and write it from memory for a star.");
    if (special.length) words.append(make("p", "", special.join(" ")));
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
    drawScore(score, r.marks);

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

  // ---------- Search (Ctrl + K) ----------
  let found = [], chosen = 0;
  const surprise = () => {
    const all = inLanguage(language), fresh = all.filter((p) => !saved.marks[link(language, p)] && p !== program);
    const from = fresh.length ? fresh : all;
    go(from[Math.floor(Math.random() * from.length)]);
  };
  const actions = () => [
    { text: "Go to the home page", note: "Action", act: () => go(null) },
    { text: "Surprise me with a program", note: "Action", act: surprise },
    { text: "Change between light and dark", note: "Action", act: () => recolor() },
    ...(place === "practice" ? [
      { text: "Run my code", note: "Ctrl Enter", act: run },
      { text: "Check my code", note: "Ctrl Shift Enter", act: check },
      { text: hidden ? "Show the code" : "Hide the code", note: "Action", act: () => setHidden(!hidden) },
    ] : []),
  ];
  function search() {
    const words = $("search").value.toLowerCase().split(/\s+/).filter(Boolean);
    const fits = (text) => words.every((w) => text.toLowerCase().includes(w));
    const programs = [];
    for (const l of [language, ...Object.keys(LANGUAGES).filter((x) => x !== language)]) {
      if (l !== language && !words.length) break;
      for (const p of inLanguage(l)) {
        const v = p.languages[l];
        if (!fits(`${v.title} ${v.idea} ${p.id} ${LANGUAGES[l]}`)) continue;
        // a match in the title is better than one in the description
        programs.push({ text: v.title, note: LANGUAGES[l], act: () => go(p, l), rank: (fits(v.title) ? 0 : 1) + (l === language ? 0 : 0.5) });
      }
    }
    // titles first, then actions, then descriptions. With nothing typed, actions come first
    const acts = actions().filter((a) => fits(a.text)).map((a) => Object.assign(a, { rank: words.length ? 0.75 : -1 }));
    found = [...acts, ...programs].sort((a, b) => a.rank - b.rank).slice(0, 50);
    chosen = 0;
    const box = $("results");
    box.textContent = "";
    found.forEach((x, i) => {
      const row = make("div");
      row.id = "result" + i;
      row.setAttribute("role", "option");
      row.append(make("span", "", x.text), make("small", "", x.note));
      row.onmousemove = () => { if (chosen !== i) choose(i); };
      row.onclick = () => pick(i);
      box.append(row);
    });
    if (!found.length) box.append(make("p", "", "Nothing found. Try a shorter word, like sort or tree."));
    choose(0);
  }
  function choose(i) {
    chosen = i;
    [...$("results").children].forEach((row, n) => row.setAttribute("aria-selected", String(n === i)));
    const row = $("result" + i);
    if (row) row.scrollIntoView({ block: "nearest" });
    $("search").setAttribute("aria-activedescendant", row ? row.id : "");
  }
  function pick(i) {
    if (!found[i]) return;
    $("palette").close();
    found[i].act();
  }
  function openSearch() {
    if ($("palette").open) return;
    $("search").value = "";
    $("palette").showModal();
    search();
  }
  $("search").oninput = search;
  $("search").onkeydown = (e) => {
    const move = { ArrowDown: 1, ArrowUp: -1 }[e.key];
    if (move && found.length) {
      e.preventDefault();
      choose((chosen + move + found.length) % found.length);
    } else if (e.key === "Enter") {
      e.preventDefault();
      pick(chosen);
    }
  };
  $("palette").onclick = (e) => { if (e.target === $("palette")) $("palette").close(); };
  $("find").onclick = openSearch;

  // ---------- Light and dark ----------
  const root = document.documentElement;
  function recolor() {
    let done = false;
    const change = () => {
      if (done) return;
      done = true;
      root.dataset.theme = saved.theme = root.dataset.theme === "dark" ? "light" : "dark";
      save();
    };
    if (!document.startViewTransition || calm()) return change();
    // The new colours spread from the button like ink
    const r = $("theme").getBoundingClientRect(), x = r.left + r.width / 2, y = r.top + r.height / 2;
    root.classList.add("recolor");
    setTimeout(change, 300);
    const t = document.startViewTransition(change);
    t.ready.then(() => root.animate(
      { clipPath: [`circle(0 at ${x}px ${y}px)`, `circle(${Math.hypot(innerWidth, innerHeight)}px at ${x}px ${y}px)`] },
      { duration: 550, easing: "cubic-bezier(.4, 0, .2, 1)", pseudoElement: "::view-transition-new(root)" })).catch(() => {});
    t.finished.catch(() => {}).then(() => root.classList.remove("recolor"));
  }
  root.dataset.theme = saved.theme || (matchMedia("(prefers-color-scheme: dark)").matches ? "dark" : "light");
  $("theme").onclick = recolor;

  // ---------- Buttons ----------
  $("menu").onclick = (e) => {
    e.stopPropagation();
    setMenu($("practice").classList.contains("wide"));
  };
  document.querySelector(".work").addEventListener("click", closeMenu);
  document.addEventListener("keydown", (e) => {
    if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === "k") {
      e.preventDefault();
      openSearch();
    } else if (e.key === "Escape") closeMenu();
  });
  document.addEventListener("click", (e) => {
    const a = e.target.closest && e.target.closest(".cells a");
    if (a) clicked = a;
  });
  $("languages").onclick = (e) => { if (e.target.dataset.language) chooseLanguage(e.target.dataset.language); };
  $("bookTabs").onclick = (e) => { if (e.target.dataset.tab) bookTab(e.target.dataset.tab); };
  $("deskTabs").onclick = (e) => { if (e.target.dataset.tab) deskTab(e.target.dataset.tab); };
  $("views").onclick = (e) => { if (e.target.dataset.view) view(e.target.dataset.view); };
  $("hide").onclick = () => setHidden(!hidden);
  $("show").onclick = () => setHidden(false);
  $("run").onclick = run;
  $("check").onclick = check;
  $("surprise").onclick = surprise;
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

  window.addEventListener("hashchange", show);
  document.fonts.ready.then(() => {
    document.querySelectorAll(".segments").forEach(slideThumb);
    refresh();
  });
  view("read");
  show();
})();
