"""
Checks the whole repo. Needs only Python, gcc and g++.

    python tests/run_tests.py                 check everything
    python tests/run_tests.py --sanitize      also find memory errors and leaks (Linux)
    python tests/run_tests.py 06_linked       only files with this text in the path

1. Compiles every C and C++ program. A warning counts as a failure.
2. Runs every program and compares it with the OUTPUT block at the bottom of the file.
3. Runs the edge case tests in tests/edge_cases.
"""
import argparse
import json
import os
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INPUTS = json.loads((ROOT / "tests" / "inputs.json").read_text(encoding="utf-8"))
SANITIZE = ["-g", "-fsanitize=address,undefined", "-fno-sanitize-recover=all"]
COMPILER = {".c": ["gcc", "-std=c99"], ".cpp": ["g++", "-std=c++11"]}


def clean(text):
    """Spaces at line ends and empty lines at the start or end do not matter."""
    return "\n".join(line.rstrip() for line in text.strip("\n").split("\n"))


def expected_output(path, typed):
    text = path.read_text(encoding="utf-8")
    if "\nOUTPUT\n------\n" not in text:
        return None
    block = text.rsplit("\nOUTPUT\n------\n", 1)[1]
    end = '"""' if path.suffix == ".py" else "*/"
    block = block[:block.rindex(end)]
    # The OUTPUT block shows what the user typed, but a program does not print it
    position = 0
    for line in typed:
        position = block.index(line + "\n", position)
        block = block[:position] + block[position + len(line) + 1:]
    return clean(block)


def run(command, folder, typed=()):
    env = dict(os.environ, PYTHONIOENCODING="utf-8")
    return subprocess.run(command, cwd=folder, env=env, timeout=60, capture_output=True,
                          input="".join(line + "\n" for line in typed),
                          encoding="utf-8", errors="replace")


def check(path, flags):
    """Returns an error message, or None if the file is fine."""
    is_test = "edge_cases" in path.parts
    with tempfile.TemporaryDirectory(ignore_cleanup_errors=True) as folder:
        command = [sys.executable, str(path)]
        if path.suffix != ".py":
            app = str(Path(folder) / "app.exe")
            built = run(COMPILER[path.suffix] + ["-Wall", "-Wextra", *flags, "-I", str(ROOT),
                                                 str(path), "-o", app, "-lm"], folder)
            if built.returncode or built.stderr:
                return "does not compile cleanly\n" + built.stderr
            command = [app]

        typed = []
        if not is_test:
            key = path.relative_to(ROOT).with_suffix("").as_posix().split("/", 1)[1]
            typed = INPUTS.get(key, [])
        try:
            result = run(command, folder, typed)
        except subprocess.TimeoutExpired:
            return "did not finish in 60 seconds"
        if result.returncode:
            return f"exit code {result.returncode}\n{result.stdout[-1500:]}\n{result.stderr[-3000:]}"
        if is_test:
            return None

        expected = expected_output(path, typed)
        if expected is None:
            return "has no OUTPUT block"
        actual = clean(result.stdout)
        if actual != expected:
            return f"output is different\n--- in the file\n{expected}\n--- real\n{actual}"
    return None


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("filter", nargs="*", help="text in the path")
    parser.add_argument("--sanitize", action="store_true")
    options = parser.parse_args()

    files = [p for folder in ("C", "CPP", "Python", "tests/edge_cases")
             for p in sorted((ROOT / folder).rglob("*")) if p.suffix in (".c", ".cpp", ".py")]
    if options.filter:
        files = [p for p in files if any(f in p.as_posix() for f in options.filter)]
    if not files:
        sys.exit("No files found")

    flags = SANITIZE if options.sanitize else []
    with ThreadPoolExecutor(min(6, os.cpu_count() or 2)) as pool:
        errors = list(pool.map(lambda p: check(p, flags), files))
    failed = [(p, e) for p, e in zip(files, errors) if e]
    for path, error in failed:
        print(f"FAIL {path.relative_to(ROOT).as_posix()}: {error}\n")
    print(f"{len(files) - len(failed)} passed, {len(failed)} failed")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
