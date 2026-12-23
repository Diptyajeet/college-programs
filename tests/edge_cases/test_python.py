"""Edge cases for the Python programs: empty, single element, duplicates."""
import contextlib
import io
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


if __name__ == "__main__":
    unittest.main()
