/* The teacher. Gives marks out of 100 and remarks.
   It follows fixed rules (no AI), so the same code always gets the same marks.

     Compiles          15
     Correct output    45   (30 for programs that read input)
     Other inputs      25   (only for programs that read input)
     Method            20 or 10
     Safety            10   (warnings, crashes, memory mistakes)
     Readability       10                                                    */
(function (root) {
  "use strict";

  // ---------- Reading the code ----------

  /* Removes comments and texts, so words inside them do not confuse the checks.
     Line numbers stay the same. */
  function scan(code, language) {
    const python = language === "Python";
    const comments = [], strings = [];
    let bare = "", i = 0;
    const blank = (s) => s.replace(/[^\n]/g, " ");
    while (i < code.length) {
      const c = code[i], two = code.substr(i, 2), three = code.substr(i, 3);
      let end;
      if (python ? c === "#" : two === "//") {
        end = code.indexOf("\n", i);
        if (end < 0) end = code.length;
        comments.push(code.slice(i, end));
        bare += blank(code.slice(i, end));
      } else if (!python && two === "/*") {
        end = code.indexOf("*/", i + 2);
        end = end < 0 ? code.length : end + 2;
        comments.push(code.slice(i, end));
        bare += blank(code.slice(i, end));
      } else if (python && (three === '"""' || three === "'''")) {
        end = code.indexOf(three, i + 3);
        end = end < 0 ? code.length : end + 3;
        const first = /(^|\n)[ \t]*$/.test(code.slice(0, i));
        (first ? comments : strings).push(code.slice(i + 3, end - 3));
        bare += blank(code.slice(i, end));
      } else if (c === '"' || c === "'") {
        end = i + 1;
        while (end < code.length && code[end] !== c && code[end] !== "\n") end += code[end] === "\\" ? 2 : 1;
        end = Math.min(end + 1, code.length);
        strings.push(code.slice(i + 1, end - 1));
        bare += c + blank(code.slice(i + 1, end - 1)) + c;
      } else {
        end = i + 1;
        bare += c;
      }
      i = end;
    }
    return { bare, comments, strings };
  }

  /* All functions the student wrote: [{name, body}] */
  function functions(bare, language) {
    const found = [];
    if (language === "Python") {
      const lines = bare.split("\n");
      lines.forEach((line, i) => {
        const m = /^(\s*)def\s+(\w+)/.exec(line);
        if (!m) return;
        let j = i + 1;
        while (j < lines.length && (!lines[j].trim() || /^\s*/.exec(lines[j])[0].length > m[1].length)) j++;
        found.push({ name: m[2], body: lines.slice(i + 1, j).join("\n") });
      });
      return found;
    }
    const open = [];
    let last = 0;
    for (let i = 0; i < bare.length; i++) {
      const c = bare[i];
      if (c === "{") {
        const before = bare.slice(Math.max(last, i - 400), i).replace(/^\s*#.*$/gm, "");
        const m = /([A-Za-z_~]\w*)\s*\([^{}]*\)[^(){}=]*$/.exec(before);
        const isFunction = m && !/^(if|for|while|switch|catch|sizeof|return)$/.test(m[1]);
        open.push({ name: isFunction ? m[1] : null, start: i + 1 });
        last = i + 1;
      } else if (c === "}") {
        const f = open.pop();
        if (f && f.name) found.push({ name: f.name, body: bare.slice(f.start, i) });
        last = i + 1;
      } else if (c === ";") last = i + 1;
    }
    return found;
  }

  // ---------- Method: which ideas does the program use? ----------

  const LOOP = /\b(for|while)\b/;
  const IDEAS = {
    C: [
      ["a loop", LOOP, "Use for or while to repeat work."],
      ["a condition", /\bif\b|\bswitch\b|\?/, "Use if, switch or ?: to choose between cases."],
      ["an array", /\w\s*\[[^\]]*\]/, "Store the values in an array."],
      ["a structure", /\bstruct\b/, "Group related values with struct."],
      ["pointers", /\*\s*\w+\s*(=|,|\)|;)|->/, "Use pointers (* and &) here."],
      ["dynamic memory", /\b(malloc|calloc|realloc)\s*\(/, "Ask for memory with malloc or calloc."],
      ["freeing memory", /\bfree\s*\(/, "Give the memory back with free()."],
      ["a file", /\bfopen\s*\(/, "Open a file with fopen and close it with fclose."],
      ["macros", /^\s*#\s*define\s+\w+\(/m, "Write a macro with #define."],
      ["enum", /\benum\b/, "Name the numbers with enum."],
      ["union", /\bunion\b/, "Share one memory place with union."],
      ["static", /\bstatic\b/, "Use static to keep the value between calls."],
      ["bit operations", /<<|>>|[^&]&[^&]\s*\(?\d|\^/, "Work on the bits with &, |, ^, << and >>."],
      ["function pointers", /\(\s*\*\s*\w+\s*\)\s*\(/, "Pass a function to another function: int (*f)(int, int)."],
    ],
    CPP: [
      ["a loop", LOOP, "Use for or while to repeat work."],
      ["a condition", /\bif\b|\bswitch\b|\?/, "Use if, switch or ?: to choose between cases."],
      ["an array or a container", /\w\s*\[[^\]]*\]|\b(vector|array|list|deque|map|set|queue|stack|string)\b/, "Store the values in a vector or another container."],
      ["a class or a structure", /\b(class|struct)\s+\w+/, "Group data and functions in a class."],
      ["pointers", /->|\bnullptr\b|_ptr\b/, "Connect the nodes with pointers."],
      ["a template", /\btemplate\s*</, "Write template <typename T> so it works for every type."],
      ["exceptions", /\bthrow\b|\bcatch\b/, "Report a problem with throw and handle it with catch."],
      ["smart pointers", /\b(unique|shared|weak)_ptr\b/, "Use unique_ptr or shared_ptr as the owner."],
      ["virtual functions", /\bvirtual\b|\boverride\b/, "Use virtual so the child class can change the function."],
      ["inheritance", /\bclass\s+\w+\s*:\s*/, "Build one class from another: class Child : public Parent."],
      ["a file", /\b[io]?fstream\b|\bfopen\b/, "Use ofstream to write and ifstream to read."],
      ["string streams", /\b[io]?stringstream\b/, "Read the parts of a text with stringstream."],
    ],
    Python: [
      ["a loop", /\b(for|while)\b/, "Use for or while to repeat work."],
      ["a condition", /\bif\b/, "Use if to choose between cases."],
      ["a list, dictionary or set", /[[{]|\b(list|dict|set|deque|defaultdict|Counter)\s*\(/, "Store the values in a list, a dictionary or a set."],
      ["a class", /\bclass\s+\w+/, "Group data and functions in a class."],
      ["exceptions", /\btry\b/, "Handle the problem with try and except."],
      ["a file", /\bopen\s*\(/, "Open the file with: with open(...) as f."],
      ["yield", /\byield\b/, "Give one value at a time with yield."],
      ["lambda", /\blambda\b/, "Write a small function with lambda."],
      ["a decorator", /^\s*@\w+/m, "Put @name above the function."],
      ["*args or **kwargs", /def\s+\w+\([^)]*\*\w+/, "Take any number of values with *args."],
      ["a database", /\bsqlite3\b/, "Use the sqlite3 module."],
      ["threads", /\bthreading\b|\bThread\s*\(/, "Use the threading module."],
    ],
  };

  function ideas(bare, language) {
    const list = IDEAS[language].filter((x) => x[1].test(bare)).map((x) => ({ name: x[0], tip: x[2] }));
    const mine = functions(bare, language).filter((f) => f.name !== "main");
    if (mine.length) list.push({ name: "your own functions", tip: "Divide the work into functions. Each one does one job." });
    if (mine.some((f) => new RegExp("\\b" + f.name.replace("~", "") + "\\s*\\(").test(f.body))) {
      list.push({ name: "recursion", tip: "Let the function call itself with a smaller problem." });
    }
    return list;
  }

  // ---------- Comparing outputs ----------

  const tidy = (s) => s.replace(/\s+/g, " ").trim();
  const loose = (s) => s.toLowerCase().replace(/[^a-z0-9.\-]+/g, "").replace(/\.+$/, "");
  const numbers = (s) => (s.match(/-?\d+(\.\d+)?/g) || []).map(Number);

  /* 1 = the same, 0 = wrong, between = nearly right. kind tells what is different. */
  function compareLine(want, got, hasInput) {
    const letters = /[a-z0-9]/i.test(want);
    // In a star pattern the spaces are part of the answer
    if (!letters) return want.trimEnd() === got.trimEnd() ? { mark: 1 } : { mark: 0 };
    const a = tidy(want), b = tidy(got);
    if (a === b) return { mark: 1 };
    // __LINE__ is different in every student's file
    if (/line number \d+$/.test(a) && a.replace(/\d+$/, "") === b.replace(/\d+$/, "")) return { mark: 1 };
    if (hasInput && a.includes(":")) {
      const answer = a.slice(a.indexOf(":") + 1).trim();
      if (answer && (b === answer || b.endsWith(" " + answer) || b.endsWith(":" + answer))) return { mark: 1, kind: "prompt" };
    }
    if (loose(a) === loose(b)) return { mark: 0.9, kind: "style" };
    const x = numbers(a), y = numbers(b);
    if (x.length && x.length === y.length && x.every((n, i) => n === y[i])) {
      const words = (s) => s.toLowerCase().match(/[a-z]+/g) || [];
      const wa = words(a), wb = words(b);
      const common = wa.filter((w) => wb.includes(w)).length;
      if (!wa.length || common / wa.length >= 0.4) return { mark: 0.75, kind: "wording" };
    }
    return { mark: 0 };
  }

  /* Puts the lines side by side, so one missing line does not make all others wrong */
  function compareOutput(expected, actual, hasInput) {
    const split = (s) => s.split("\n").filter((l) => l.trim());
    const want = split(expected), got = split(actual).slice(0, 400);
    const n = want.length, m = got.length;
    const best = Array.from({ length: n + 1 }, () => new Float64Array(m + 1));
    const pair = (i, j) => compareLine(want[i], got[j], hasInput);
    for (let i = n - 1; i >= 0; i--) {
      for (let j = m - 1; j >= 0; j--) {
        best[i][j] = Math.max(best[i + 1][j], best[i][j + 1], best[i + 1][j + 1] + pair(i, j).mark);
      }
    }
    const rows = [];
    let i = 0, j = 0, missing = [], extra = [];
    const flush = () => {
      const count = Math.max(missing.length, extra.length);
      for (let k = 0; k < count; k++) rows.push({ want: missing[k], got: extra[k], mark: 0 });
      missing = [];
      extra = [];
    };
    while (i < n || j < m) {
      const p = i < n && j < m ? pair(i, j) : null;
      if (p && p.mark > 0 && Math.abs(best[i][j] - best[i + 1][j + 1] - p.mark) < 1e-9) {
        flush();
        rows.push({ want: want[i++], got: got[j++], mark: p.mark, kind: p.kind });
      } else if (j >= m || (i < n && best[i + 1][j] >= best[i][j + 1])) missing.push(want[i++]);
      else extra.push(got[j++]);
    }
    flush();
    const tooMany = rows.filter((r) => r.want === undefined).length;
    return { rows, score: n ? best[0][0] / (n + tooMany * 0.5) : 0 };
  }

  /* Did the student only print the answer, without calculating it? */
  function copiedAnswers(expected, studentStrings, bookStrings) {
    const parts = (list) => new Set(list.join("\n").replace(/\\n/g, "\n").replace(/\\t/g, " ").split("\n").map(tidy));
    const mine = parts(studentStrings), book = parts(bookStrings);
    const isIn = (texts, line) => {
      const answer = line.slice(line.indexOf(":") + 1).trim();
      return texts.has(line) || (/\d/.test(answer) && answer.length > 3 && texts.has(answer));
    };
    // Lines that are fixed text in the book program too are fine
    const lines = expected.split("\n").map(tidy).filter((l) => /\d/.test(l) && l.length > 3 && !isIn(book, l));
    const copied = lines.filter((l) => isIn(mine, l));
    return lines.length > 0 && copied.length / lines.length >= 0.5;
  }

  // ---------- Explaining mistakes in simple words ----------

  const COMPILER_HINTS = [
    [/expected .*';'|expected ',' or ';'/, "A semicolon ; is missing. Look at the end of the line BEFORE this one too."],
    [/expected declaration or statement at end of input|expected '}' at end/, "A closing bracket } is missing somewhere. Count your { and }."],
    [/expected '\)'/, "A closing bracket ) is missing."],
    [/expected unqualified-id|expected declaration/, "Code is outside a function. You may have one } too many."],
    [/'(cout|cin|endl|string|vector|map|stack|queue|set)' was not declared/, "Write the correct #include, and using namespace std; at the top."],
    [/implicit declaration of function '(\w+)'/, "The compiler does not know this function. Include its header, check the spelling, or write it above main."],
    [/undefined reference to .main/, "There is no main function. Every program starts from main."],
    [/undefined reference/, "This function is called, but its code does not exist. Check the spelling."],
    [/undeclared|was not declared/, "This name does not exist here. Declare it first, or check the spelling."],
    [/format '%/, "The % sign in printf or scanf does not match the variable. int = %d, float = %f, char = %c, text = %s. scanf also needs &."],
    [/unused (variable|parameter)/, "You made this variable but never used it. Remove it or use it."],
    [/uninitialized/, "This variable is used before it has a value. Start it with a value, like int sum = 0;"],
    [/control reaches end of non-void/, "This function must return a value on every path."],
    [/assignment used as truth value|suggest parentheses around assignment/, "= stores a value. Use == to compare."],
    [/too (few|many) arguments/, "The number of values in the call does not match the function."],
    [/conflicting types|previous declaration/, "The same name is declared in two different ways."],
    [/makes (integer|pointer) from|incompatible (pointer )?type|invalid conversion|cannot convert/, "The types do not match. Check * and &, and what the function returns."],
    [/comparison of integer expressions of different signedness/, "size() is never negative (unsigned). Use size_t or (int)v.size()."],
    [/No such file|no such file/, "This header does not exist. Check the spelling in #include."],
    [/stray/, "There is a strange character. This happens when code is copied from a PDF or a chat. Type it again."],
    [/no return statement/, "The function promises a value, so it needs a return."],
    [/no match for/, "This operator does not work for these types. Check << with cout and >> with cin."],
    [/redefinition|redeclar/, "The same name is made twice. Rename or remove one."],
  ];

  const PYTHON_HINTS = [
    [/IndentationError|TabError/, "The spaces at the start of the line are wrong. Use 4 spaces for each level, after every line that ends with :"],
    [/expected ':'/, "A colon : is missing at the end of if, for, while, def, class or else."],
    [/was never closed|unmatched/, "An opening and a closing bracket do not match."],
    [/unterminated string/, "A text is not closed. Add the missing quote."],
    [/SyntaxError/, "Python cannot understand this line. Look for a missing bracket, quote, comma or colon here or one line above."],
    [/NameError/, "This name does not exist. Check the spelling, or give it a value first."],
    [/TypeError.*(str|int).*(str|int)|TypeError: unsupported operand/, "You mixed different types. input() gives text, so change it with int() or float()."],
    [/TypeError/, "A value has the wrong type, or a function got the wrong number of values."],
    [/IndexError/, "The index is outside the list. The last index is len(a) - 1."],
    [/KeyError/, "This key is not in the dictionary. Check with in, or use .get()."],
    [/ZeroDivisionError/, "You divided by zero. Check the number first."],
    [/AttributeError/, "This object does not have that function or variable. Check the spelling, and check for None."],
    [/ValueError/, "The value is not suitable, for example int('abc') or two numbers on one line. Use split()."],
    [/EOFError/, "The program asks for more input than the question gives. Check how many times you call input()."],
    [/RecursionError/, "The function calls itself forever. Add a stopping case at the top."],
    [/ModuleNotFoundError|ImportError/, "This module is not available. Check the spelling of the import."],
  ];

  const MEMORY_HINTS = [
    [/heap-use-after-free/, "You used memory after free or delete. Save what you need before you free it."],
    [/attempting double-free/, "The same memory was freed twice."],
    [/heap-buffer-overflow|stack-buffer-overflow|global-buffer-overflow|out of bounds/, "You went outside an array. The last index is size - 1. Check < and <= in your loop."],
    [/stack-overflow/, "Too many function calls. Your recursion may have no stopping case."],
    [/null pointer|SEGV on unknown address/, "You used a pointer that is NULL. Check it before you use -> or *."],
    [/detected memory leaks/, "Memory was not given back. Free every malloc, or delete every new, before the program ends."],
    [/signed integer overflow/, "The number is too big for int. Use long long."],
    [/division by zero/, "You divided by zero. Check the number first."],
    [/runtime error/, "The program does something that C and C++ do not allow."],
  ];

  /* The message without the compiler's codes, then the simple explanation */
  function describe(message, hint) {
    const text = message.replace(/\s*\[-W[^\]]*\]/, "").trim();
    return `${text}${/[.?!]$/.test(text) ? "" : "."} ${hint}`.trim();
  }

  const explain = (hints, text) => (hints.find((h) => h[0].test(text)) || [0, ""])[1];

  /* The line in the student's code where a crash report points to */
  function crashLine(text, language) {
    const pattern = language === "Python" ? /line (\d+)/g : /example\.(?:c|cpp):(\d+)/g;
    const all = [...text.matchAll(pattern)];
    if (!all.length) return 0;
    return +(language === "Python" ? all[all.length - 1] : all[0])[1];
  }

  // ---------- Readability ----------

  function readability(code, scanned, language) {
    const lines = code.split("\n"), bare = scanned.bare.split("\n");
    const used = bare.filter((l) => l.trim().length > 1).length;
    const comments = scanned.comments.filter((c) => c.replace(/[^a-z]/gi, "").length > 3 && !/TODO/.test(c)).length;
    const needed = used <= 8 ? 0 : Math.min(3, Math.ceil(used / 30));
    const commentMarks = needed ? Math.min(4, Math.round((comments / needed) * 4)) : 4;

    let wrongLine = 0, wrong = 0, checked = 0;
    if (language !== "Python") {
      let depth = 0;
      bare.forEach((line, i) => {
        const t = line.trim();
        if (t && !t.startsWith("#")) {
          const level = depth - (t.startsWith("}") ? 1 : 0);
          if (level > 0 && !/^(public|private|protected|case|default)\b|^\w+:$/.test(t)) {
            checked++;
            if (!/^\s/.test(lines[i])) {
              wrong++;
              wrongLine = wrongLine || i + 1;
            }
          }
        }
        depth = Math.max(0, depth + (line.match(/{/g) || []).length - (line.match(/}/g) || []).length);
      });
    }
    const indentMarks = checked ? Math.round(4 * (1 - wrong / checked)) : 4;
    const long = lines.findIndex((l) => l.length > 100) + 1;
    return { marks: commentMarks + indentMarks + (long ? 0 : 2), commentMarks, indentMarks, wrongLine, long };
  }

  // ---------- The complete check ----------

  const GRADES = [
    [90, "A+", "Excellent work!"], [80, "A", "Very good!"], [70, "B", "Good. A few things to improve."],
    [55, "C", "You are on the right way."], [40, "D", "The start is there. Keep going."],
    [0, "E", "Do not worry. Fix one mistake at a time."],
  ];

  /* book = the program from the repo {code, tests}
     run  = async (language, code, input, safety) => result (see runner.js)
     Gives {marks, grade, verdict, parts, good, improve, comparison, output} */
  async function judge(language, code, book, run) {
    const good = [], improve = [];
    const fix = (text, line) => improve.push({ text, line: line || 0 });
    const mine = scan(code, language), original = scan(book.code, language);
    const hasMore = book.tests.length > 1;
    const parts = [
      { name: "Compiles", marks: 0, out: 15 },
      { name: "Correct output", marks: 0, out: hasMore ? 30 : 45 },
      { name: "Method", marks: 0, out: hasMore ? 10 : 20 },
      { name: "Safety", marks: 0, out: 10 },
      { name: "Readability", marks: 0, out: 10 },
    ];
    if (hasMore) parts.splice(2, 0, { name: "Other inputs", marks: 0, out: 25 });
    const part = (name) => parts.find((p) => p.name === name);
    const report = { parts, good, improve, comparison: null, output: "" };

    function finish() {
      const total = Math.round(parts.reduce((sum, p) => sum + p.marks, 0));
      parts.forEach((p) => { p.marks = Math.round(p.marks * 10) / 10; });
      const g = GRADES.find((x) => total >= x[0]);
      return Object.assign(report, { marks: total, grade: report.almost && g[1] === "A+" ? "A" : g[1], verdict: report.almost ? "Nearly perfect, but one input still fails." : g[2] });
    }

    if (mine.bare.replace(/\s/g, "").length < 5) {
      fix("There is no code yet. Write your program and check again.");
      return finish();
    }

    const open = mine.comments.filter((c) => /TODO \d/.test(c)).length;
    if (open) fix(`${open} TODO ${open === 1 ? "line is" : "lines are"} still not written.`);

    // 1. Run it with the sample input. For C and C++ also run a copy that looks for memory mistakes.
    const sample = book.tests[0];
    const [first, safe] = await Promise.all([
      run(language, code, sample.input, false),
      language === "Python" ? null : run(language, code, sample.input, true),
    ]);
    const python = language === "Python";
    const syntaxError = python && /(SyntaxError|IndentationError|TabError)/.test(first.err) && !first.out;

    // 2. Method and readability can be judged even when the code does not compile
    const needed = ideas(original.bare, language);
    const used = ideas(mine.bare, language).map((x) => x.name);
    const missing = needed.filter((x) => !used.includes(x.name));
    const have = needed.length - missing.length;
    // There is more than one good way, so one idea may be missing if most are there
    const allowed = needed.length >= 4 && have >= needed.length / 2 ? 1 : 0;
    const method = needed.length ? Math.min(1, (have + allowed) / needed.length) : 1;
    const read = readability(code, mine, language);

    if (!first.built || syntaxError) {
      part("Method").marks = method * part("Method").out * 0.3;
      part("Readability").marks = read.marks * 0.4;
      if (syntaxError) {
        const message = first.err.trim().split("\n").pop();
        fix(describe(message, explain(PYTHON_HINTS, first.err)), crashLine(first.err, language));
      } else {
        const errors = first.errors.length ? first.errors : [{ line: 0, text: "The program does not compile." }];
        errors.slice(0, 3).forEach((e) => fix(describe(e.text, explain(COMPILER_HINTS, e.text)), e.line));
        if (errors.length > 1) fix("Fix the FIRST error and check again. The others often disappear with it.");
      }
      report.output = syntaxError ? first.err : first.buildText;
      return finish();
    }
    part("Compiles").marks = 15;
    good.push(python ? "Python understands your code." : "Your code compiles.");

    // 3. The output
    const comparison = compareOutput(sample.output, first.out, !!sample.input);
    report.comparison = comparison.rows;
    report.output = first.out + (first.err ? "\n" + first.err : "");
    part("Correct output").marks = comparison.score * part("Correct output").out;

    const crashed = !first.stopped && first.code !== 0;
    if (first.stopped) {
      fix("The program did not stop, so it was closed. Check the loop: does the condition become false? Does the variable change?");
    } else if (crashed && python) {
      const message = first.err.trim().split("\n").pop();
      fix(describe(message, explain(PYTHON_HINTS, first.err)), crashLine(first.err, language));
    } else if (crashed && (first.code >= 128 || first.code < 0) && !(safe && safe.err)) {
      fix("The program crashed while running. Check array indexes, pointers and division by zero.");
    } else if (crashed && first.code < 128) {
      fix(`The program ended with code ${first.code}. End main with return 0; when everything is fine.`);
    }

    const rows = comparison.rows;
    if (comparison.score > 0.999) {
      good.push(rows.length === 1 ? "The output is correct." : `All ${rows.length} lines of the output are correct.`);
    } else if (!first.out.trim()) {
      if (!first.stopped && !crashed) fix("Your program prints nothing. Use " + { C: "printf", CPP: "cout", Python: "print" }[language] + " to show the result.");
    } else if (!first.stopped && !crashed) {
      const correct = rows.filter((r) => r.mark === 1).length, total = rows.filter((r) => r.want !== undefined).length;
      if (correct) good.push(`${correct} of ${total} output lines are correct.`);
      const wrong = rows.find((r) => r.mark === 0);
      if (wrong) {
        if (wrong.got === undefined) fix(`This line is missing in your output: "${tidy(wrong.want)}"`);
        else if (wrong.want === undefined) fix(`Your program prints something extra: "${tidy(wrong.got).slice(0, 80)}"`);
        else {
          const a = numbers(wrong.want), b = numbers(wrong.got);
          const different = a.length === b.length ? a.findIndex((x, i) => x !== b[i]) : -1;
          let hint = "";
          if (!/[a-z0-9]/i.test(wrong.want)) hint = " In a pattern, count the spaces too.";
          else if (different >= 0 && Math.abs(a[different] - b[different]) === 1) hint = " The number is wrong by 1. Check where your loop starts and stops, and < or <=.";
          else if (different >= 0 && !python && Math.trunc(a[different]) === b[different]) hint = " The decimal part is lost. int / int gives an int, so make one of them a float.";
          fix(`First wrong line: it should be "${tidy(wrong.want).slice(0, 90)}" but you print "${tidy(wrong.got).slice(0, 90)}".${hint}`);
        }
      }
      if (rows.some((r) => r.kind === "style")) fix("Some lines are right, but the spaces, capital letters or signs are a little different.");
      if (rows.some((r) => r.kind === "wording")) fix("The numbers are right in some lines, but the words are different.");
    }

    // 4. Other inputs
    if (hasMore) {
      const results = first.stopped ? [] : await Promise.all(book.tests.slice(1).map(async (t) => {
        const r = await run(language, code, t.input, false);
        return { test: t, score: r.stopped ? 0 : compareOutput(t.output, r.out, true).score };
      }));
      const count = book.tests.length - 1;
      const passed = results.filter((r) => r.score > 0.85);
      part("Other inputs").marks = (passed.length / count) * 25;
      if (passed.length === count) good.push(`It also works with ${count} other ${count === 1 ? "input" : "inputs"}.`);
      else if (results.length && comparison.score > 0.85) {
        report.almost = true;
        const bad = results.find((r) => r.score <= 0.85);
        fix(`It gives a wrong answer for the input "${tidy(bad.test.input)}". Type it in the Input box and press Run to see why.`);
      }
    }

    // 5. Method
    part("Method").marks = method * part("Method").out;
    if (!needed.length && comparison.score < 0.05) part("Method").marks = 0;
    const copied = copiedAnswers(sample.output, mine.strings, original.strings);
    if (copied) {
      part("Method").marks = 0;
      part("Correct output").marks *= 0.4;
      fix("You printed the answers as fixed text. Let the program calculate them, so it also works for other values.");
    } else if (method >= 1 && needed.length) {
      good.push("Good method: you used " + needed.filter((x) => used.includes(x.name)).slice(0, 4).map((x) => x.name).join(", ") + ".");
    }
    if (!copied) {
      missing.slice(0, 2).forEach((x) => fix(`${method >= 1 ? "Another way to try" : "Missing"}: ${x.name}. ${x.tip}`));
    }

    // 6. Safety
    let safety = 10;
    if (python) {
      if (crashed) safety = 0;
    } else {
      if (first.warnings.length) {
        safety -= Math.min(5, 2 + first.warnings.length);
        first.warnings.slice(0, 2).forEach((w) => fix(describe("Warning: " + w.text, explain(COMPILER_HINTS, w.text)), w.line));
      }
      const memory = safe && safe.err ? explain(MEMORY_HINTS, safe.err) : "";
      if (memory) {
        safety -= 5;
        fix(memory, crashLine(safe.err, language));
      }
      if (first.stopped || (crashed && !memory)) safety -= 5;
      if (safety === 10 && safe && comparison.score > 0.05) good.push("No warnings and no memory mistakes.");
    }
    if (first.stopped) safety = 0;
    part("Safety").marks = Math.max(0, safety);

    // 7. Readability
    part("Readability").marks = read.marks;
    if (read.commentMarks < 4) fix("Add a few short comments. Explain WHY, not what every line does.");
    if (read.indentMarks < 4) fix("Move the code inside { } to the right with 4 spaces.", read.wrongLine);
    if (read.long) fix("This line is very long. Break it into two lines.", read.long);
    if (read.marks === 10 && comparison.score > 0.05) good.push("Clean code, easy to read.");

    // An empty program is also "safe" and "clean", so these marks need some correct output
    const share = 0.2 + 0.8 * Math.min(1, comparison.score * 2);
    part("Safety").marks *= share;
    part("Readability").marks *= share;

    // 8. Special remark for code that is the same as the book
    const flat = (s) => s.bare.replace(/\s+/g, "");
    if (flat(mine) === flat(original)) report.same = true;

    return finish();
  }

  // ---------- Starting code for the student ----------

  const EMPTY = {
    C: "#include <stdio.h>\n\nint main()\n{\n    \n    return 0;\n}\n",
    CPP: "#include <iostream>\nusing namespace std;\n\nint main()\n{\n    \n    return 0;\n}\n",
    Python: "",
  };

  /* Easy: about every fourth line is taken out */
  function gaps(code, language) {
    const python = language === "Python";
    const lines = code.split("\n"), bare = scan(code, language).bare.split("\n");
    const mark = python ? "# " : "// ";
    let count = 0, seen = 0, brackets = 0, inside = false;
    const result = lines.map((line, i) => {
      const text = bare[i].trim();
      const before = brackets;
      brackets += (bare[i].match(/[([{]/g) || []).length - (bare[i].match(/[)\]}]/g) || []).length;
      if (python) inside = true;
      else if (/^\s*{/.test(bare[i])) inside = true;
      const complete = python
        ? before === 0 && brackets === 0 && !/[:\\]$/.test(text) && !/^(import|from|@|class|def|pass|else|try|return$)/.test(text)
        : /^\s/.test(line) && inside && /;$/.test(text) && !/^(#|}|return 0|struct|using|for)/.test(text) &&
          (text.match(/\(/g) || []).length === (text.match(/\)/g) || []).length;
      // Python needs at least one line in every block, and a text can go over many lines
      const plainText = python && /"""|'''/.test(line);
      if (!text || !complete || plainText || !/[=(]|return|\+\+|--/.test(text)) return line;
      seen++;
      if (seen % 4 !== 2) return line;
      count++;
      const comment = line.slice(bare[i].trimEnd().length).trim().replace(/^(\/\/|#)\s*/, "");
      const space = /^\s*/.exec(line)[0];
      return `${space}${mark}TODO ${count}: write this line${comment ? " (" + comment + ")" : ""}`;
    });
    return count ? result.join("\n") : null;
  }

  /* Medium: main is given, the student writes the functions */
  function functionBodies(code, language) {
    const lines = code.split("\n"), result = [];
    let count = 0;
    for (let i = 0; i < lines.length; i++) {
      result.push(lines[i]);
      if (language === "Python") {
        if (!/^def .*:\s*(#.*)?$/.test(lines[i])) continue;
        let j = i + 1;
        while (j < lines.length && (!lines[j].trim() || /^\s/.test(lines[j]))) j++;
        while (!lines[j - 1].trim()) j--;
        result.push("    pass  # TODO " + ++count + ": write this function");
        i = j - 1;
      } else {
        if (!/^[A-Za-z].*\)\s*(\/\/.*)?$/.test(lines[i]) || /\bmain\s*\(/.test(lines[i]) || lines[i + 1] !== "{") continue;
        const j = lines.indexOf("}", i);
        if (j < 0) continue;
        result.push("{", "    // TODO " + ++count + ": write this function", "}");
        i = j;
      }
    }
    return count ? result.join("\n") : null;
  }

  function starter(level, code, language) {
    if (level === "gaps") return gaps(code, language);
    if (level === "functions") return functionBodies(code, language);
    return EMPTY[language];
  }

  root.Teacher = { judge, starter, compareOutput, scan, functions, ideas };
})(typeof window === "undefined" ? globalThis : window);
