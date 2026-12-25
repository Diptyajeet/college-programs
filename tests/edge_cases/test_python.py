"""Edge cases for the Python programs: empty, single element, duplicates."""
import contextlib
import io
import itertools
import random
import re
import runpy
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2] / "Python"
BASIC, ADVANCED, INTERVIEW = "2nd-Year/Basic-DSA", "2nd-Year/Advanced-DSA", "Extra/Interview-DSA"


def load(folder, name):
    """Runs a program without showing its output, and returns its functions."""
    with contextlib.redirect_stdout(io.StringIO()):
        return runpy.run_path(str(ROOT / folder / (name + ".py")))


def printed(function, *args):
    """All numbers that a function prints."""
    text = io.StringIO()
    with contextlib.redirect_stdout(text):
        function(*args)
    return [int(x) for x in re.findall(r"-?\d+", text.getvalue())]


class TestLists(unittest.TestCase):
    def test_linked_list(self):
        a = load(BASIC, "06_linked_list")["LinkedList"]()
        a.delete_value(5)                           # empty list
        a.reverse()
        self.assertEqual(printed(a.display, ""), [])
        a.insert_end(5)                             # single element
        a.reverse()
        self.assertEqual(printed(a.display, ""), [5])
        a.delete_value(5)
        self.assertEqual(printed(a.display, ""), [])
        for x in [7, 7, 8]:                         # duplicates
            a.insert_end(x)
        a.delete_value(7)
        a.delete_value(100)
        self.assertEqual(printed(a.display, ""), [7, 8])

    def test_doubly_linked_list(self):
        a = load(BASIC, "07_doubly_linked_list")["DoublyList"]()
        a.delete_value(5)
        self.assertEqual(printed(a.display), [])
        a.insert_end(5)
        self.assertEqual(printed(a.display), [5, 5])        # forward and backward
        a.delete_value(5)
        self.assertEqual(printed(a.display), [])
        for x in [7, 7, 8]:
            a.insert_end(x)
        a.delete_value(7)
        self.assertEqual(printed(a.display), [7, 8, 8, 7])

    def test_circular_linked_list(self):
        a = load(BASIC, "08_circular_linked_list")["CircularList"]()
        a.delete_first()
        self.assertEqual(printed(a.display), [])
        a.insert_end(5)
        self.assertEqual(printed(a.display), [5, 5])        # 5 and back to 5
        a.delete_first()
        self.assertEqual(printed(a.display), [])


class TestTrees(unittest.TestCase):
    def test_binary_search_tree(self):
        p = load(BASIC, "13_binary_search_tree")
        self.assertFalse(p["search"](None, 5))
        self.assertIsNone(p["delete_node"](None, 5))
        root = p["insert"](None, 5)
        self.assertIsNone(p["delete_node"](root, 5))
        root = None
        for x in [5, 5, 3, 8]:                      # 5 is stored only once
            root = p["insert"](root, x)
        self.assertEqual(printed(p["inorder"], root), [3, 5, 8])
        root = p["delete_node"](root, 5)            # root with two children
        self.assertEqual(printed(p["inorder"], root), [3, 8])

    def test_avl_tree(self):
        p = load(ADVANCED, "05_avl_tree")
        for values in [[3, 2, 1], [1, 2, 3], [3, 1, 2], [1, 3, 2], [1, 2, 2, 3]]:
            root = None
            for x in values:
                root = p["insert"](root, x)
            self.assertEqual(printed(p["preorder"], root), [2, 1, 3])
        root = None
        for x in range(100):
            root = p["insert"](root, x)
        self.assertEqual(root.height, 7)

    def test_threaded_binary_tree(self):
        p = load(ADVANCED, "06_threaded_binary_tree")
        self.assertEqual(printed(p["inorder"], None), [])
        root = None
        for x in [5, 5, 3]:
            root = p["insert"](root, x)
        self.assertEqual(printed(p["inorder"], root), [3, 5, 5])


class TestAlgorithms(unittest.TestCase):
    def test_sorting(self):
        merge_sort = load(ADVANCED, "01_merge_sort")["merge_sort"]
        quick_sort = load(ADVANCED, "02_quick_sort")["quick_sort"]
        heap_sort = load(ADVANCED, "03_heap_sort")["heap_sort"]
        for a in [[], [5], [4, 4, 4, 4], [3, -1, 3, 0, -1, 9, 3], [3, 2, 1]]:
            self.assertEqual(merge_sort(a[:]), sorted(a))
            q, h = a[:], a[:]
            quick_sort(q, 0, len(q) - 1)
            heap_sort(h)
            self.assertEqual(q, sorted(a))
            self.assertEqual(h, sorted(a))

    def test_first_and_last(self):
        find = load(INTERVIEW, "05_first_and_last")["find"]
        self.assertEqual(find([], 5, True), -1)
        self.assertEqual((find([5], 5, True), find([5], 5, False)), (0, 0))
        self.assertEqual((find([4] * 4, 4, True), find([4] * 4, 4, False)), (0, 3))

    def test_kmp(self):
        kmp = load(INTERVIEW, "14_kmp")["kmp"]
        self.assertEqual(kmp("", "A"), [])
        self.assertEqual(kmp("ABC", ""), [])
        self.assertEqual(kmp("AB", "ABC"), [])
        self.assertEqual(kmp("AAAA", "AA"), [0, 1, 2])
        self.assertEqual(kmp("AABAAAB", "AAAB"), [3])

    def test_topological_sort(self):
        sort = load(ADVANCED, "20_topological_sort")["topological_sort"]
        self.assertEqual(sort({}), [])
        self.assertEqual(sort({0: []}), [0])
        self.assertEqual(sort({0: [0]}), [])                # it waits for itself
        self.assertEqual(sort({0: [1, 1], 1: []}), [0, 1])  # same edge twice

    def test_union_find(self):
        u = load(INTERVIEW, "15_union_find")["UnionFind"](1000)
        self.assertFalse(u.unite(2, 2))
        self.assertTrue(u.unite(0, 1))
        self.assertFalse(u.unite(1, 0))
        for i in range(1000):
            u.unite(0, i)
        self.assertEqual(u.groups, 1)


class TestInterviewQuestions(unittest.TestCase):
    def test_compare_with_slow(self):
        """Compares every fast answer with a slow and simple one."""
        f = {}
        for name in ("16_two_sum", "18_majority_element", "19_rotate_array", "20_stock_profit",
                     "25_house_robber", "28_sliding_window_maximum", "29_kth_largest",
                     "30_largest_rectangle", "31_trapping_rain_water", "33_increasing_subsequence"):
            f.update(load(INTERVIEW, name))
        numbers = random.Random(1)
        for round in range(1000):
            a = [numbers.randrange(7) for _ in range(round % 9)]        # also the empty list
            n = len(a)
            pairs = [(i, j) for i in range(n) for j in range(i + 1, n) if a[i] + a[j] == 5]
            answer = f["two_sum"](a, 5)
            self.assertTrue(answer in pairs if pairs else answer is None)
            self.assertEqual(f["majority"](a), next((x for x in a if a.count(x) > n // 2), None))
            parts = [(i, j) for i in range(n) for j in range(i, n)]
            self.assertEqual(f["max_profit"](a), max([a[j] - a[i] for i, j in parts], default=0))
            self.assertEqual(f["largest_rectangle"](a),
                             max([min(a[i:j + 1]) * (j - i + 1) for i, j in parts], default=0))
            self.assertEqual(f["trap"](a),
                             sum(min(max(a[:i + 1]), max(a[i:])) - a[i] for i in range(n)))
            sets = [s for size in range(n + 1) for s in itertools.combinations(range(n), size)]
            self.assertEqual(f["rob"](a), max(
                sum(a[i] for i in s) for s in sets if all(y - x > 1 for x, y in zip(s, s[1:]))))
            self.assertEqual(f["longest_increasing"](a), max(
                len(s) for s in sets if all(a[x] < a[y] for x, y in zip(s, s[1:]))))
            for k in range(1, n + 1):
                self.assertEqual(f["window_maximum"](a, k), [max(a[i:i + k]) for i in range(n - k + 1)])
                self.assertEqual(f["kth_largest"](a, k), sorted(a, reverse=True)[k - 1])
                turned = a[:]
                f["rotate_right"](turned, k)
                self.assertEqual(turned, a[-k:] + a[:-k])

    def test_rotated_search(self):
        search = load(INTERVIEW, "27_rotated_search")["search_rotated"]
        for n in range(7):
            for k in range(max(n, 1)):
                a = [2 * i for i in range(n)]
                a = a[k:] + a[:k]
                for key in range(-1, 2 * n + 1):
                    self.assertEqual(search(a, key), a.index(key) if key in a else -1)

    def test_words(self):
        is_anagram = load(INTERVIEW, "17_anagram")["is_anagram"]
        self.assertTrue(is_anagram("", ""))
        self.assertFalse(is_anagram("a", ""))
        self.assertFalse(is_anagram("", "a"))
        exists = load(INTERVIEW, "35_word_search")["exists"]
        grid = [list("AAA"), list("AAB")]
        self.assertTrue(exists(grid, "AAAAAB"))
        self.assertFalse(exists(grid, "AAAAAA"))

    def test_intervals(self):
        merge = load(INTERVIEW, "26_merge_intervals")["merge_intervals"]
        self.assertEqual(merge([]), [])
        self.assertEqual(merge([[5, 6], [1, 9], [2, 3], [9, 10]]), [[1, 10]])

    def test_lists(self):
        f = load(INTERVIEW, "21_merge_sorted_lists")
        self.assertIsNone(f["merge"](None, None))
        merged = f["merge"](f["make_list"]([1, 1, 5]), f["make_list"]([1, 5]))
        self.assertEqual(printed(f["display"], "", merged), [1, 1, 1, 5, 5])
        f = load(INTERVIEW, "22_middle_of_list")
        two = f["Node"](2)
        one = f["Node"](1, two)
        self.assertIsNone(f["middle"](None))
        self.assertIs(f["middle"](two), two)
        self.assertIs(f["middle"](one), two)
        self.assertIs(f["kth_from_end"](one, 2), one)
        self.assertIsNone(f["kth_from_end"](one, 3))

    def test_trees(self):
        f = load(INTERVIEW, "24_tree_diameter")
        self.assertEqual(f["measure"](None), (0, 0))
        self.assertEqual(f["measure"](f["Node"](1, None, f["Node"](2))), (2, 1))
        f = load(INTERVIEW, "32_lowest_common_ancestor")
        root = f["Node"](1, None, f["Node"](2))
        self.assertEqual(f["lca"](root, 2, 2).data, 2)
        self.assertEqual(f["lca"](root, 2, 1).data, 1)

    def test_stack_and_cache(self):
        s = load(INTERVIEW, "23_min_stack")["MinStack"]()
        self.assertFalse(s.pop())
        s.push(7)
        s.push(7)
        s.pop()
        self.assertEqual(s.get_min(), 7)
        c = load(INTERVIEW, "34_lru_cache")["LRUCache"](1)
        c.put(5, -1)                                # -1 is also a value
        c.put(5, 8)
        self.assertEqual(c.get(5), 8)
        c.put(6, 9)
        self.assertEqual((c.get(5), c.get(6)), (-1, 9))


if __name__ == "__main__":
    unittest.main()
