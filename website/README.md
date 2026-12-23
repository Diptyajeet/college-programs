# Practice website

Read a program on the left, write it yourself on the right, and press **Check my code**.

## Run it on your computer

```
python website/build.py
python -m http.server 8000 --directory website
```

Then open http://localhost:8000. You need gcc, g++ and Python for the first command, and the internet to run code.

## Files

| File | Job |
|---|---|
| `build.py` | Makes `programs.js` from the `C`, `CPP` and `Python` folders |
| `runner.js` | Sends code to a free online compiler: Compiler Explorer, or Wandbox as a backup |
| `teacher.js` | Gives marks and remarks |
| `app.js`, `index.html`, `style.css` | The page |
| `test_teacher.js` | Checks that every original program gets at least 95 marks |

## Shortcuts

| Keys | Job |
|---|---|
| Ctrl + K | Search programs and actions |
| Ctrl + Enter | Run |
| Ctrl + Shift + Enter | Check my code |
| Ctrl + / | Comment or uncomment lines |
| Tab | Take the suggestion |

## Marks

| Part | Marks | What is checked |
|---|---|---|
| Compiles | 15 | No errors |
| Correct output | 45 | Compared line by line. Small differences lose only a few marks |
| Method | 20 | Uses the same kind of ideas: loops, functions, recursion, pointers... |
| Safety | 10 | No warnings, crashes, memory mistakes or leaks |
| Readability | 10 | Comments, indentation, short lines |

Programs that read input are also tested with other inputs: output 30, other inputs 25, method 10.

The teacher follows fixed rules, not AI. It can miss a good solution that works in a very different way, so read the remarks and think too.
