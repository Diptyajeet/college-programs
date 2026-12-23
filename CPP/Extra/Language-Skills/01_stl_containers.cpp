/*
 * Program : STL containers: vector, map, set and more
 * Idea    : Ready-made data structures. Pick the one that matches the job.
 * Time    : see comments
 */

#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <set>
#include <deque>
#include <queue>
#include <string>
using namespace std;

int main()
{
    // vector: array that grows. Use it by default.
    vector<int> v = {30, 10, 20};
    v.push_back(40);                        // O(1) on average
    cout << "vector: size " << v.size() << ", last " << v.back() << endl;

    // map: key -> value, keys stay SORTED. O(log n)
    map<string, int> marks;
    marks["Priya"] = 91;
    marks["Amit"] = 78;
    cout << "map:";
    for (auto &p : marks)                   // first = key, second = value
        cout << " " << p.first << "=" << p.second;
    cout << endl;

    // unordered_map: same idea, NO order, but faster. O(1) on average
    unordered_map<char, int> count;
    for (char ch : string("banana"))
        count[ch]++;                        // a new key starts from 0
    cout << "unordered_map: a appears " << count['a'] << " times" << endl;

    // set: sorted, no duplicates. O(log n)
    set<int> s = {5, 1, 5, 3, 1};
    cout << "set:";
    for (int x : s)
        cout << " " << x;
    cout << (s.count(3) ? " (3 is inside)" : "") << endl;

    // deque: add and remove at both ends. O(1)
    deque<int> d = {2, 3};
    d.push_front(1);
    d.push_back(4);
    cout << "deque: front " << d.front() << ", back " << d.back() << endl;

    // priority_queue: the biggest value is always on top
    priority_queue<int> pq;
    for (int x : v)
        pq.push(x);
    cout << "priority_queue: top " << pq.top() << endl;
    return 0;
}

/*
OUTPUT
------
vector: size 4, last 40
map: Amit=78 Priya=91
unordered_map: a appears 3 times
set: 1 3 5 (3 is inside)
deque: front 1, back 4
priority_queue: top 40
*/
