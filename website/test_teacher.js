/* Every original program must get at least 95 marks from the teacher.
   Uses a fake compiler that always gives the correct output, so no internet is needed.

       python website/build.py
       node website/test_teacher.js                                             */
"use strict";
const fs = require("fs");
const path = require("path");
const vm = require("vm");

globalThis.window = globalThis;
for (const file of ["programs.js", "teacher.js"]) {
  vm.runInThisContext(fs.readFileSync(path.join(__dirname, file), "utf8"), { filename: file });
}

(async () => {
  let count = 0, failed = 0;
  for (const program of DATA.programs) {
    for (const [language, book] of Object.entries(program.languages)) {
      const compiler = async (_, code, input) => ({
        built: true, buildText: "", errors: [], warnings: [], err: "", code: 0, stopped: false,
        out: code === book.code ? book.tests.find((t) => t.input === input).output : "",
      });
      const good = await Teacher.judge(language, book.code, book, compiler);
      const empty = await Teacher.judge(language, Teacher.starter("empty", book.code, language), book, compiler);
      count++;
      if (good.marks < 95 || empty.marks > 20) {
        failed++;
        console.log(`FAIL ${language}/${program.id}: original ${good.marks}, empty page ${empty.marks}`);
        good.improve.forEach((x) => console.log("   " + x.text));
      }
    }
  }
  console.log(`${count - failed} passed, ${failed} failed`);
  process.exit(failed ? 1 : 0);
})();
