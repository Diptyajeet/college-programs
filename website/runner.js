/* Sends code to a free online compiler and gives back a simple result.
   First choice: Compiler Explorer (godbolt.org). Backup: Wandbox (wandbox.org). */
(function (root) {
  "use strict";

  const FLAGS = { C: "-std=c99 -Wall -Wextra -lm", CPP: "-std=c++11 -Wall -Wextra -lm", Python: "" };
  const SAFETY = " -g -fsanitize=address,undefined";
  const GODBOLT = { C: ["cg132", "c"], CPP: ["g132", "c++"], Python: ["python313", "python"] };
  const WANDBOX = { C: "gcc-13.2.0-c", CPP: "gcc-13.2.0", Python: "cpython-3.13.18" };
  const MAX_OUTPUT = 20000;

  const plain = (s) => s.replace(/\x1b\[[0-9;]*[A-Za-z]/g, "").replace(/\/app\/(output\.s|example\.py)|prog\.py/g, "your code");
  const join = (lines) => plain((lines || []).map((l) => l.text).join("\n"));

  // "Too many requests" is normal for a free service: wait a little and try again
  async function post(url, body) {
    for (let wait = 2000; ; wait *= 2) {
      try {
        return await send(url, body);
      } catch (e) {
        if (e.message !== "HTTP 429" || wait > 8000) throw e;
        await new Promise((done) => setTimeout(done, wait + Math.random() * 1000));
      }
    }
  }

  async function send(url, body) {
    const stop = new AbortController();
    const timer = setTimeout(() => stop.abort(), 30000);
    try {
      const reply = await fetch(url, {
        method: "POST", signal: stop.signal, body: JSON.stringify(body),
        headers: { "Content-Type": "application/json", Accept: "application/json" },
      });
      if (!reply.ok) throw new Error("HTTP " + reply.status);
      return await reply.json();
    } finally {
      clearTimeout(timer);
    }
  }

  // Finds "file:5:2: error: text" lines
  function problems(text) {
    const found = [];
    for (const line of plain(text).split("\n")) {
      const m = /^[^\s:]+:(\d+):(?:(\d+):)?\s*(fatal error|error|warning):\s*(.*)$/.exec(line);
      if (m) found.push({ line: +m[1], kind: m[3] === "warning" ? "warning" : "error", text: m[4] });
      else if (/undefined reference to/.test(line)) {
        found.push({ line: 0, kind: "error", text: line.replace(/^.*(undefined reference to)/, "$1") });
      }
    }
    return found;
  }

  function result(language, built, buildText, out, err, code, slow, service) {
    const list = language === "Python" ? [] : problems(buildText);
    return {
      built, buildText: plain(buildText), errors: list.filter((p) => p.kind === "error"),
      warnings: list.filter((p) => p.kind === "warning"),
      out: out.slice(0, MAX_OUTPUT), err: plain(err).slice(0, MAX_OUTPUT), code,
      stopped: slow || code === 143 || code === 137 || code === 124, service,
    };
  }

  async function godbolt(language, source, input, safety) {
    const [compiler, lang] = GODBOLT[language];
    const flags = FLAGS[language] + (safety && language !== "Python" ? SAFETY : "");
    const r = await post(`https://godbolt.org/api/compiler/${compiler}/compile`, {
      source, lang, allowStoreCodeDebug: false,
      options: {
        userArguments: flags, executeParameters: { args: [], stdin: input },
        compilerOptions: { executorRequest: true }, filters: { execute: true }, tools: [], libraries: [],
      },
    });
    const build = r.buildResult || {};
    const buildText = join(build.stderr) + "\n" + join(build.stdout);
    if (!r.didExecute && build.code === 0) throw new Error("The compiler did not run the program");
    return result(language, !!r.didExecute, buildText, join(r.stdout), join(r.stderr), r.code, r.timedOut, "godbolt.org");
  }

  async function wandbox(language, source, input) {
    const r = await post("https://wandbox.org/api/compile.json", {
      compiler: WANDBOX[language], code: source, stdin: input,
      "compiler-option-raw": FLAGS[language].split(" ").join("\n"),
    });
    const text = r.compiler_error || "";
    const built = !problems(text).some((p) => p.kind === "error");
    return result(language, built, text, (r.program_output || "").replace(/\n$/, ""), r.program_error || "",
      Number(r.status) || 0, !!r.signal, "wandbox.org");
  }

  /* safety = true also looks for memory mistakes. Only Compiler Explorer can do that. */
  async function runCode(language, source, input, safety) {
    try {
      return await godbolt(language, source, input || "", safety);
    } catch (first) {
      if (safety) return null;
      try {
        return await wandbox(language, source, input || "");
      } catch (second) {
        throw new Error("The online compiler did not answer. Check your internet and try again in a minute.");
      }
    }
  }

  root.runCode = runCode;
})(typeof window === "undefined" ? globalThis : window);
