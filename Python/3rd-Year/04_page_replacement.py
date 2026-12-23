"""
Program : OS: FIFO and LRU page replacement
Idea    : FIFO removes the oldest page. LRU removes the page not used for the longest time.
Time    : O(n x frames)
"""

def count_faults(pages, frames, use_lru):
    memory = []                     # first = next page to remove, last = newest
    faults = 0
    for page in pages:
        if page in memory:          # hit: page is already in memory
            if use_lru:             # LRU: it was used now, move it to the end
                memory.remove(page)
                memory.append(page)
            continue
        faults += 1
        if len(memory) == frames:
            memory.pop(0)           # memory is full: remove one
        memory.append(page)
    return faults


pages = [7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2]
print("Pages:", *pages)
print("Frames = 3")
print("FIFO page faults =", count_faults(pages, 3, False))
print("LRU page faults =", count_faults(pages, 3, True))

"""
OUTPUT
------
Pages: 7 0 1 2 0 3 0 4 2 3 0 3 2
Frames = 3
FIFO page faults = 10
LRU page faults = 9
"""
