#include "tests/edge_cases/check.h"

// Every program has its own main, and some use the same names, so we rename them
#define main main16
#include "C/Extra/Interview-DSA/16_two_sum.c"
#undef main
#define main main17
#include "C/Extra/Interview-DSA/17_anagram.c"
#undef main
#define main main18
#include "C/Extra/Interview-DSA/18_majority_element.c"
#undef main
#define main main19
#include "C/Extra/Interview-DSA/19_rotate_array.c"
#undef main
#define main main20
#include "C/Extra/Interview-DSA/20_stock_profit.c"
#undef main
#define main main21
#define Node Node21
#include "C/Extra/Interview-DSA/21_merge_sorted_lists.c"
#undef Node
#undef main
#define main main22
#define Node Node22
#include "C/Extra/Interview-DSA/22_middle_of_list.c"
#undef Node
#undef main
#define main main23
#include "C/Extra/Interview-DSA/23_min_stack.c"
#undef main
#define main main24
#define Node Node24
#include "C/Extra/Interview-DSA/24_tree_diameter.c"
#undef Node
#undef main
#define main main25
#include "C/Extra/Interview-DSA/25_house_robber.c"
#undef main
#define main main26
#include "C/Extra/Interview-DSA/26_merge_intervals.c"
#undef main
#define main main27
#include "C/Extra/Interview-DSA/27_rotated_search.c"
#undef main
#define main main28
#include "C/Extra/Interview-DSA/28_sliding_window_maximum.c"
#undef main
#define main main29
#include "C/Extra/Interview-DSA/29_kth_largest.c"
#undef main
#define main main30
#include "C/Extra/Interview-DSA/30_largest_rectangle.c"
#undef main
#define main main31
#include "C/Extra/Interview-DSA/31_trapping_rain_water.c"
#undef main
#define main main32
#define Node Node32
#define new_node new_node32
#define free_tree free_tree32
#include "C/Extra/Interview-DSA/32_lowest_common_ancestor.c"
#undef free_tree
#undef new_node
#undef Node
#undef main
#define main main33
#include "C/Extra/Interview-DSA/33_increasing_subsequence.c"
#undef main
#define main main34
#define Node Node34
#include "C/Extra/Interview-DSA/34_lru_cache.c"
#undef Node
#undef main
#define main main35
#include "C/Extra/Interview-DSA/35_word_search.c"
#undef main

int larger(int x, int y) { return x > y ? x : y; }
int smaller(int x, int y) { return x < y ? x : y; }

// Compares every fast answer with a slow and simple one
void compare_with_slow(int a[], int n)
{
    int i = 0, j = 0, x = 0, b[8], answer[8];

    int target = a[0] + 2, pair = 0;
    for (int p = 0; p < n; p++)
        for (int q = p + 1; q < n; q++)
            pair |= a[p] + a[q] == target;
    CHECK(two_sum(a, n, target, &i, &j) == pair);
    CHECK(!pair || (i < j && a[i] + a[j] == target));

    int common = 0, profit = 0, area = 0, water = 0;
    for (int p = 0; p < n; p++)
    {
        int count = 0, low = a[p], left = 0, right = 0;
        for (int q = 0; q < n; q++)
        {
            count += a[q] == a[p];
            if (q <= p)
                left = larger(left, a[q]);
            if (q >= p)
            {
                right = larger(right, a[q]);
                low = smaller(low, a[q]);
                profit = larger(profit, a[q] - a[p]);
                area = larger(area, low * (q - p + 1));
            }
        }
        common |= count > n / 2;
        water += smaller(left, right) - a[p];
    }
    CHECK(majority(a, n, &x) == common);
    CHECK(max_profit(a, n) == profit);
    CHECK(largest_rectangle(a, n) == area);
    CHECK(trap(a, n) == water);

    int money = 0, longest = 0;
    for (int set = 0; set < 1 << n; set++)          // every way to choose some numbers
    {
        int sum = 0, length = 0, last = -1, rising = 1;
        for (int p = 0; p < n; p++)
            if (set >> p & 1)
            {
                sum += a[p];
                length++;
                rising &= a[p] > last;
                last = a[p];
            }
        if (!(set & set << 1))
            money = larger(money, sum);
        if (rising)
            longest = larger(longest, length);
    }
    CHECK(rob(a, n) == money);
    CHECK(longest_increasing(a, n) == longest);

    for (int k = 1; k <= n; k++)
    {
        CHECK(window_maximum(a, n, k, answer) == n - k + 1);
        for (int p = 0; p + k <= n; p++)
        {
            int best = a[p];
            for (int q = p; q < p + k; q++)
                best = larger(best, a[q]);
            CHECK(answer[p] == best);
        }

        x = kth_largest(a, n, k);
        int above = 0, same = 0;
        for (int p = 0; p < n; p++)
        {
            above += a[p] > x;
            same += a[p] == x;
        }
        CHECK(above < k && k <= above + same);

        for (int p = 0; p < n; p++)
            b[p] = a[p];
        rotate_right(b, n, k);
        for (int p = 0; p < n; p++)
            CHECK(b[(p + k) % n] == a[p]);
    }
}

void test_lists(void)
{
    int x[] = {1, 1, 5};
    CHECK(merge(NULL, NULL) == NULL);
    struct Node21 *list = merge(make_list(x, 3), NULL);
    list = merge(list, make_list(x, 3));
    int sorted = 1, count = 1;
    for (struct Node21 *p = list; p->next != NULL; p = p->next, count++)
        sorted &= p->data <= p->next->data;
    CHECK(sorted && count == 6);
    free_list(list);

    struct Node22 two = {2, NULL}, one = {1, &two};
    CHECK(middle(NULL) == NULL && middle(&two) == &two && middle(&one) == &two);
    CHECK(kth_from_end(&one, 2) == &one && kth_from_end(&one, 3) == NULL);
}

void test_trees(void)
{
    int best = 0;
    CHECK(height(NULL, &best) == 0 && best == 0);
    struct Node24 *a = new_node(1, NULL, new_node(2, NULL, NULL));
    CHECK(height(a, &best) == 2 && best == 1);
    free_tree(a);

    struct Node32 *b = new_node32(1, NULL, new_node32(2, NULL, NULL));
    CHECK(lca(b, 2, 2)->data == 2 && lca(b, 2, 1)->data == 1);
    free_tree32(b);
}

void test_stack_and_cache(void)
{
    struct MinStack s;
    s.top = -1;
    CHECK(!pop(&s));
    for (int i = 0; i < MAX; i++)
        CHECK(push(&s, 7));
    CHECK(!push(&s, 7));                            // full
    CHECK(pop(&s) && s.min[s.top] == 7);            // the same minimum many times

    struct Cache c;
    init(&c, 1);
    put(&c, 5, -1);                                 // -1 is also a value
    put(&c, 5, -1);
    put(&c, 5, 8);
    CHECK(c.size == 1 && get(&c, 5) == 8);
    put(&c, 6, 9);
    CHECK(c.size == 1 && get(&c, 5) == -1 && get(&c, 6) == 9);
    remove_oldest(&c);
}

int main()
{
    unsigned seed = 1;
    for (int round = 0; round < 3000; round++)
    {
        int a[8], n = 1 + round % 8;
        for (int i = 0; i < n; i++)
        {
            seed = seed * 1103515245u + 12345u;
            a[i] = seed / 65536 % 7;                // small numbers, so there are duplicates
        }
        compare_with_slow(a, n);
    }

    int one[] = {-5}, i, j;
    CHECK(!two_sum(one, 0, 0, &i, &j) && !two_sum(one, 1, -10, &i, &j));
    CHECK(max_profit(one, 0) == 0 && rob(one, 0) == 0 && trap(one, 0) == 0);
    CHECK(largest_rectangle(one, 0) == 0 && longest_increasing(one, 0) == 0);
    CHECK(window_maximum(one, 1, 2, &i) == 0 && kth_largest(one, 1, 1) == -5);
    rotate_right(one, 0, 3);

    CHECK(is_anagram("", "") && !is_anagram("a", "") && !is_anagram("", "a"));

    struct Interval v[] = {{5, 6}, {1, 9}, {2, 3}, {9, 10}};
    CHECK(merge_intervals(v, 0) == 0);
    CHECK(merge_intervals(v, 4) == 1 && v[0].start == 1 && v[0].end == 10);

    for (int n = 0; n <= 6; n++)                    // every size, every rotation, every key
        for (int k = 0; k < larger(n, 1); k++)
        {
            int a[6];
            for (int p = 0; p < n; p++)
                a[(p + k) % n] = 2 * p;
            for (int key = -1; key <= 2 * n; key++)
            {
                int at = search_rotated(a, n, key), here = key >= 0 && key < 2 * n && key % 2 == 0;
                CHECK(here ? at >= 0 && a[at] == key : at == -1);
            }
        }

    char grid[ROWS][COLS + 1] = {"AAAA", "AAAA", "AAAB"};
    CHECK(exists(grid, "AAAAAAAAAAAB") && !exists(grid, "AAAAAAAAAAAA"));
    CHECK(exists(grid, "B") && !exists(grid, "C"));

    test_lists();
    test_trees();
    test_stack_and_cache();
    return RESULT;
}
