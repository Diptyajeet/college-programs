"""
Makes website/programs.js from the programs in C, CPP and Python.

    python website/build.py
    python -m http.server 8000 --directory website      then open http://localhost:8000

The website never changes the programs. Run this again after you change one.
"""
import json
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tests"))
from run_tests import COMPILER, INPUTS, clean, expected_output, run  # noqa: E402

SECTIONS = [
    ("1st-Year", "1st Year: Basics"),
    ("2nd-Year/Basic-DSA", "2nd Year: Basic DSA"),
    ("2nd-Year/Advanced-DSA", "2nd Year: Advanced DSA"),
    ("3rd-Year", "3rd Year: OS, CN, DBMS"),
    ("4th-Year", "4th Year: ML, Crypto, NLP"),
    ("Extra/Language-Skills", "Extra: Language Skills"),
    ("Extra/Interview-DSA/Basic", "Extra: Interview DSA, Basic"),
    ("Extra/Interview-DSA/Advanced", "Extra: Interview DSA, Advanced"),
]
# Both levels are in one folder. These numbers are the advanced ones
INTERVIEW = "Extra/Interview-DSA"
INTERVIEW_ADVANCED = {*range(9, 16), *range(26, 36)}
FOLDERS = ["1st-Year", "2nd-Year/Basic-DSA", "2nd-Year/Advanced-DSA", "3rd-Year", "4th-Year",
           "Extra/Language-Skills", INTERVIEW]
LANGUAGES = {"C": ".c", "CPP": ".cpp", "Python": ".py"}

# The online compiler does not allow network sockets
CANNOT_RUN = {"3rd-Year/11_tcp_socket"}

# More inputs for the programs that read input. The teacher tries these too,
# so a program that only prints the sample answer does not get full marks.
MORE_INPUTS = {
    "1st-Year/01_basics": [["200"], ["9"]],
    "1st-Year/02_area_and_volume": [["10 4", "3 5"]],
    "1st-Year/03_simple_interest": [["5000 7 3"]],
    "1st-Year/04_celsius_to_fahrenheit": [["0"], ["100"]],
    "1st-Year/05_pass_fail_and_grade": [["32 90 90"], ["95 95 95"]],
    "1st-Year/06_income_tax": [["200000"], ["600000"]],
    "1st-Year/07_leap_year": [["1900"], ["2000"], ["2023"]],
    "1st-Year/08_character_case": [["Q"], ["5"]],
    "1st-Year/09_greatest_of_four": [["-5 -2 -9 -7"], ["5 5 5 5"]],
    "1st-Year/10_multiplication_table": [["12"]],
    "1st-Year/11_sum_and_factorial": [["1"], ["10"]],
    "1st-Year/12_prime_check": [["1"], ["2"], ["25"]],
    "1st-Year/13_star_patterns": [["1"], ["6"]],
    "1st-Year/14_functions_and_recursion": [["1"], ["10"]],
    "1st-Year/18_strings": [["hello"], ["level"]],
    "2nd-Year/Basic-DSA/02_searching": [["2"], ["100"]],
    "Extra/Language-Skills/09_safe_input": [["abc", "-7"], ["99999999999", "5"]],
}


def section_of(folder, number):
    if folder != INTERVIEW:
        return folder
    return folder + ("/Advanced" if number in INTERVIEW_ADVANCED else "/Basic")


def split_file(path):
    """Returns (header fields, code without the header and the OUTPUT block)."""
    text = path.read_text(encoding="utf-8")
    start, end = ('"""', '"""') if path.suffix == ".py" else ("/*", "*/")
    header, rest = text[len(start):].split(end, 1)
    code = rest.rsplit("\nOUTPUT\n------\n", 1)[0].rsplit(start, 1)[0]
    fields = {}
    for line in header.splitlines():
        name, colon, value = line.strip(" *").partition(":")
        if colon:
            fields[name.strip()] = value.strip()
    return fields, code.strip("\n") + "\n"


def more_tests(path, key):
    """Runs the real program with other inputs, to know the correct answers."""
    tests = []
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as folder:
        command = [sys.executable, str(path)]
        if path.suffix != ".py":
            app = str(Path(folder) / "app.exe")
            built = run(COMPILER[path.suffix] + [str(path), "-o", app, "-lm"], folder)
            if built.returncode:
                sys.exit(f"{path} does not compile\n{built.stderr}")
            command = [app]
        for typed in MORE_INPUTS[key]:
            result = run(command, folder, typed)
            if result.returncode:
                sys.exit(f"{path} failed with input {typed}")
            tests.append({"input": "\n".join(typed) + "\n", "output": clean(result.stdout)})
    return tests


def real_output(path, code):
    """For a program that prints its own line number: the website shows the code
    without the header, so the number is smaller there."""
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as folder:
        source, app = Path(folder) / ("main" + path.suffix), str(Path(folder) / "app.exe")
        source.write_text(code, encoding="utf-8")
        run(COMPILER[path.suffix] + [str(source), "-o", app, "-lm"], folder)
        return clean(run([app], folder).stdout)


def main():
    if set(MORE_INPUTS) != set(INPUTS):
        sys.exit(f"MORE_INPUTS and tests/inputs.json differ: {set(MORE_INPUTS) ^ set(INPUTS)}")

    programs, jobs = {}, []
    for part in FOLDERS:
        for folder, suffix in LANGUAGES.items():
            for path in sorted((ROOT / folder / part).glob("*" + suffix)):
                key = f"{part}/{path.stem}"
                fields, code = split_file(path)
                program = programs.setdefault(key, {
                    "id": key, "section": section_of(part, int(path.stem[:2])), "number": path.stem[:2], "languages": {}})
                typed = INPUTS.get(key, [])
                version = {
                    "title": fields["Program"], "idea": fields["Idea"],
                    "time": fields.get("Time", ""), "code": code,
                    "tests": [{"input": "".join(t + "\n" for t in typed),
                               "output": expected_output(path, typed)}],
                }
                if "__LINE__" in code:
                    version["tests"][0]["output"] = real_output(path, code)
                if key in CANNOT_RUN:
                    version["cannotRun"] = True
                program["languages"][folder] = version
                if key in MORE_INPUTS:
                    jobs.append((version, path, key))

    with ThreadPoolExecutor(6) as pool:
        for (version, *_), tests in zip(jobs, pool.map(lambda j: more_tests(j[1], j[2]), jobs)):
            version["tests"] += tests

    order = [s for s, _ in SECTIONS]
    data = {"sections": [{"id": s, "title": t} for s, t in SECTIONS],
            "programs": sorted(programs.values(),
                               key=lambda p: (order.index(p["section"]), p["id"]))}
    target = ROOT / "website" / "programs.js"
    target.write_text("window.DATA = " + json.dumps(data, ensure_ascii=False) + ";\n",
                      encoding="utf-8", newline="\n")
    count = sum(len(p["languages"]) for p in programs.values())
    print(f"{count} programs, {target.stat().st_size // 1024} KB")


if __name__ == "__main__":
    main()
