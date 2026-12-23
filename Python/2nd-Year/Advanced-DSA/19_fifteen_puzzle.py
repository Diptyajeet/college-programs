"""
Program : 15 puzzle (branch and bound)
Idea    : cost = moves done + tiles in the wrong place. Always expand the state with the lowest cost.
Time    : exponential worst
"""

import heapq

START = (1, 2, 3, 4,  5, 6, 0, 8,  9, 10, 7, 11,  13, 14, 15, 12)   # 0 = empty
GOAL = tuple(range(1, 16)) + (0,)


def misplaced(board):
    return sum(1 for i in range(15) if board[i] != GOAL[i])


def next_boards(board):
    """All boards we can reach by sliding one tile."""
    b = board.index(0)
    r, c = divmod(b, 4)                     # row and column of the space
    for dr, dc in [(-1, 0), (1, 0), (0, -1), (0, 1)]:
        if 0 <= r + dr < 4 and 0 <= c + dc < 4:
            to = (r + dr) * 4 + c + dc
            new = list(board)
            new[b], new[to] = new[to], new[b]
            yield tuple(new)


def solve(start, limit=50000):
    heap = [(misplaced(start), 0, start, [start])]  # (cost, moves, board, path)
    seen = set()                            # never expand the same board twice
    while heap and len(seen) < limit:
        _, moves, board, path = heapq.heappop(heap)     # lowest cost first
        if board == GOAL:
            return path
        if board in seen:
            continue
        seen.add(board)
        for new in next_boards(board):
            if new not in seen:
                cost = moves + 1 + misplaced(new)
                heapq.heappush(heap, (cost, moves + 1, new, path + [new]))
    return None


path = solve(START)
if path is None:
    print("No answer found within the limit")
else:
    for i, board in enumerate(path):
        print("Move", i)
        for r in range(0, 16, 4):
            print("".join(f"{x or '_':>3}" for x in board[r:r + 4]))
        print()
    print("Solved in", len(path) - 1, "moves")

"""
OUTPUT
------
Move 0
  1  2  3  4
  5  6  _  8
  9 10  7 11
 13 14 15 12

Move 1
  1  2  3  4
  5  6  7  8
  9 10  _ 11
 13 14 15 12

Move 2
  1  2  3  4
  5  6  7  8
  9 10 11  _
 13 14 15 12

Move 3
  1  2  3  4
  5  6  7  8
  9 10 11 12
 13 14 15  _

Solved in 3 moves
"""
