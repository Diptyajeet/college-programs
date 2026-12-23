"""
Program : OS: producer-consumer with threads and semaphores
Idea    : Semaphores make the producer wait when the buffer is full and the consumer wait when it is empty.
Time    : O(n)
"""

import threading

SIZE, ITEMS = 2, 5
buffer = []
empty = threading.Semaphore(SIZE)   # free places in the buffer
full = threading.Semaphore(0)       # items ready to use
lock = threading.Lock()             # only one thread may touch the buffer
total = 0
biggest = 0                         # most items ever in the buffer


def producer():
    global biggest
    for i in range(1, ITEMS + 1):
        empty.acquire()             # wait if the buffer is full
        with lock:
            buffer.append(i)
            biggest = max(biggest, len(buffer))
        full.release()              # tell the consumer: one more item


def consumer():
    global total
    for _ in range(ITEMS):
        full.acquire()              # wait if the buffer is empty
        with lock:
            item = buffer.pop(0)
        empty.release()             # tell the producer: one more free place
        total += item
        print("Consumed", item)


threads = [threading.Thread(target=producer), threading.Thread(target=consumer)]
for t in threads:
    t.start()
for t in threads:
    t.join()                        # wait until both finish

print("Total of all items =", total)
print("Buffer never crossed its size:", biggest <= SIZE)

"""
OUTPUT
------
Consumed 1
Consumed 2
Consumed 3
Consumed 4
Consumed 5
Total of all items = 15
Buffer never crossed its size: True
"""
