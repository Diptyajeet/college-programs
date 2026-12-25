#include "tests/edge_cases/check.h"
#include <algorithm>
#include <deque>
#include <functional>
#include <iostream>
#include <list>
#include <queue>
#include <stack>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// Some programs use the same names, so each one gets its own namespace
namespace p16 {
#include "CPP/Extra/Interview-DSA/16_two_sum.cpp"
}
namespace p17 {
#include "CPP/Extra/Interview-DSA/17_anagram.cpp"
}
namespace p18 {
#include "CPP/Extra/Interview-DSA/18_majority_element.cpp"
}
namespace p19 {
#include "CPP/Extra/Interview-DSA/19_rotate_array.cpp"
}
namespace p20 {
#include "CPP/Extra/Interview-DSA/20_stock_profit.cpp"
}
namespace p21 {
#include "CPP/Extra/Interview-DSA/21_merge_sorted_lists.cpp"
}
namespace p22 {
#include "CPP/Extra/Interview-DSA/22_middle_of_list.cpp"
}
namespace p23 {
#include "CPP/Extra/Interview-DSA/23_min_stack.cpp"
}
namespace p24 {
#include "CPP/Extra/Interview-DSA/24_tree_diameter.cpp"
}
namespace p25 {
#include "CPP/Extra/Interview-DSA/25_house_robber.cpp"
}
namespace p26 {
#include "CPP/Extra/Interview-DSA/26_merge_intervals.cpp"
}
namespace p27 {
#include "CPP/Extra/Interview-DSA/27_rotated_search.cpp"
}
namespace p28 {
#include "CPP/Extra/Interview-DSA/28_sliding_window_maximum.cpp"
}
namespace p29 {
#include "CPP/Extra/Interview-DSA/29_kth_largest.cpp"
}
namespace p30 {
#include "CPP/Extra/Interview-DSA/30_largest_rectangle.cpp"
}
namespace p31 {
#include "CPP/Extra/Interview-DSA/31_trapping_rain_water.cpp"
}
namespace p32 {
#include "CPP/Extra/Interview-DSA/32_lowest_common_ancestor.cpp"
}
namespace p33 {
#include "CPP/Extra/Interview-DSA/33_increasing_subsequence.cpp"
}
namespace p34 {
#include "CPP/Extra/Interview-DSA/34_lru_cache.cpp"
}
namespace p35 {
#include "CPP/Extra/Interview-DSA/35_word_search.cpp"
}
using namespace std;

// Compares every fast answer with a slow and simple one
void compare_with_slow(const vector<int> &a)
{
    int n = a.size(), i = 0, j = 0, x = 0;

    int target = a[0] + 2;
    bool pair = false;
    for (int p = 0; p < n; p++)
        for (int q = p + 1; q < n; q++)
            pair = pair || a[p] + a[q] == target;
    CHECK(p16::two_sum(a, target, i, j) == pair);
    CHECK(!pair || (i < j && a[i] + a[j] == target));

    int profit = 0, area = 0, water = 0;
    bool common = false;
    for (int p = 0; p < n; p++)
    {
        common = common || count(a.begin(), a.end(), a[p]) > n / 2;
        water += min(*max_element(a.begin(), a.begin() + p + 1), *max_element(a.begin() + p, a.end())) - a[p];
        for (int q = p; q < n; q++)
        {
            profit = max(profit, a[q] - a[p]);
            area = max(area, *min_element(a.begin() + p, a.begin() + q + 1) * (q - p + 1));
        }
    }
    CHECK(p18::majority(a, x) == common);
    CHECK(p20::max_profit(a) == profit);
    CHECK(p30::largest_rectangle(a) == area);
    CHECK(p31::trap(a) == water);

    int money = 0, longest = 0;
    for (int set = 0; set < 1 << n; set++)          // every way to choose some numbers
    {
        int sum = 0, length = 0, last = -1;
        bool rising = true;
        for (int p = 0; p < n; p++)
            if (set >> p & 1)
            {
                sum += a[p];
                length++;
                rising = rising && a[p] > last;
                last = a[p];
            }
        if (!(set & set << 1))
            money = max(money, sum);
        if (rising)
            longest = max(longest, length);
    }
    CHECK(p25::rob(a) == money);
    CHECK(p33::longest_increasing(a) == longest);

    vector<int> down = a;
    sort(down.rbegin(), down.rend());
    for (int k = 1; k <= n; k++)
    {
        vector<int> slow, turned = a, ready = a;
        for (int p = 0; p + k <= n; p++)
            slow.push_back(*max_element(a.begin() + p, a.begin() + p + k));
        CHECK(p28::window_maximum(a, k) == slow);
        CHECK(p29::kth_largest(a, k) == down[k - 1]);
        p19::rotate_right(turned, k);
        rotate(ready.begin(), ready.end() - k, ready.end());
        CHECK(turned == ready);
    }
}

int main()
{
    unsigned seed = 1;
    for (int round = 0; round < 3000; round++)
    {
        vector<int> a(1 + round % 8);
        for (int &x : a)
        {
            seed = seed * 1103515245u + 12345u;
            x = seed / 65536 % 7;                   // small numbers, so there are duplicates
        }
        compare_with_slow(a);
    }

    int i, j;
    vector<int> empty;
    CHECK(!p16::two_sum(empty, 0, i, j) && !p18::majority(empty, i));
    CHECK(p20::max_profit(empty) == 0 && p25::rob(empty) == 0 && p31::trap(empty) == 0);
    CHECK(p30::largest_rectangle(empty) == 0 && p33::longest_increasing(empty) == 0);
    CHECK(p28::window_maximum({5}, 2).empty() && p28::window_maximum({5}, 0).empty());
    p19::rotate_right(empty, 3);
    CHECK(p17::is_anagram("", "") && !p17::is_anagram("a", "") && !p17::is_anagram("", "a"));

    p26::Intervals all = {{1, 10}};
    CHECK(p26::merge_intervals({}).empty());
    CHECK(p26::merge_intervals({{5, 6}, {1, 9}, {2, 3}, {9, 10}}) == all);

    for (int n = 0; n <= 6; n++)                    // every size, every rotation, every key
        for (int k = 0; k < max(n, 1); k++)
        {
            vector<int> a(n);
            for (int p = 0; p < n; p++)
                a[(p + k) % n] = 2 * p;
            for (int key = -1; key <= 2 * n; key++)
            {
                int at = p27::search_rotated(a, key);
                bool here = find(a.begin(), a.end(), key) != a.end();
                CHECK(here ? at >= 0 && a[at] == key : at == -1);
            }
        }

    vector<string> grid = {"AAAA", "AAAA", "AAAB"};
    CHECK(p35::exists(grid, "AAAAAAAAAAAB") && !p35::exists(grid, "AAAAAAAAAAAA"));

    CHECK(p21::merge_lists(nullptr, nullptr) == nullptr);
    p21::Node *list = p21::merge_lists(p21::make_list({1, 1, 5}), p21::make_list({1, 5}));
    vector<int> values, expected = {1, 1, 1, 5, 5};
    for (p21::Node *p = list; p != nullptr; p = p->next)
        values.push_back(p->data);
    CHECK(values == expected);
    p21::free_list(list);

    p22::Node two = {2, nullptr}, one = {1, &two};
    CHECK(p22::middle(nullptr) == nullptr && p22::middle(&two) == &two && p22::middle(&one) == &two);
    CHECK(p22::kth_from_end(&one, 2) == &one && p22::kth_from_end(&one, 3) == nullptr);

    p23::MinStack s;
    CHECK(!s.pop());
    s.push(7);
    s.push(7);
    CHECK(s.pop() && s.get_min() == 7);

    int best = 0;
    p24::Node *t = new p24::Node(1, nullptr, new p24::Node(2));
    CHECK(p24::height(nullptr, best) == 0 && p24::height(t, best) == 2 && best == 1);
    p24::free_tree(t);
    p32::Node *u = new p32::Node(1, nullptr, new p32::Node(2));
    CHECK(p32::lca(u, 2, 2)->data == 2 && p32::lca(u, 2, 1)->data == 1);
    p32::free_tree(u);

    p34::LRUCache c(1);
    c.put(5, -1);                                   // -1 is also a value
    c.put(5, 8);
    CHECK(c.get(5) == 8);
    c.put(6, 9);
    CHECK(c.get(5) == -1 && c.get(6) == 9);
    return RESULT;
}
