"""
Program : OS: Optimal page replacement
Idea    : Remove the page that will not be needed for the longest time. No method can have fewer faults.
Time    : O(n^2 x frames)
"""

pages = [7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2]
FRAMES = 3
memory = []
faults = 0


def next_use(page, start):
    """Index where the page is needed next. Never again = after the end."""
    return pages.index(page, start) if page in pages[start:] else len(pages)


print("Frames =", FRAMES)
for i, page in enumerate(pages):
    found = page in memory
    if not found:
        faults += 1
        if len(memory) < FRAMES:
            memory.append(page)         # there is still a free frame
        else:
            # remove the page that is needed last
            victim = max(memory, key=lambda p: next_use(p, i + 1))
            memory[memory.index(victim)] = page
    print(f"Page {page}: {'hit  ' if found else 'fault'} ", *memory)

print("Optimal page faults =", faults)
print("(FIFO needs 10 and LRU needs 9 for the same pages)")
# A real OS cannot know the future. Optimal is used to judge other methods.

"""
OUTPUT
------
Frames = 3
Page 7: fault  7
Page 0: fault  7 0
Page 1: fault  7 0 1
Page 2: fault  2 0 1
Page 0: hit    2 0 1
Page 3: fault  2 0 3
Page 0: hit    2 0 3
Page 4: fault  2 4 3
Page 2: hit    2 4 3
Page 3: hit    2 4 3
Page 0: fault  2 0 3
Page 3: hit    2 0 3
Page 2: hit    2 0 3
Optimal page faults = 7
(FIFO needs 10 and LRU needs 9 for the same pages)
"""
