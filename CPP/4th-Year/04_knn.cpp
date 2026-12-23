/*
 * Program : ML: K-nearest neighbours
 * Idea    : Look at the K closest known points and take the majority vote.
 * Time    : O(n log n) or O(n x k)
 */

#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

struct Point
{
    double x, y;
    char label;
};

int main()
{
    vector<Point> points = {
        {1, 1, 'A'}, {2, 1, 'A'}, {1, 2, 'A'},
        {6, 6, 'B'}, {7, 6, 'B'}, {6, 7, 'B'}
    };
    double x = 5, y = 5;            // which group is this point in?
    const int K = 3;

    // squared distance is enough for comparing
    auto distance = [&](const Point &p) {
        return (p.x - x) * (p.x - x) + (p.y - y) * (p.y - y);
    };
    // nearest first (stable = equal ones keep their order)
    stable_sort(points.begin(), points.end(), [&](const Point &a, const Point &b) {
        return distance(a) < distance(b);
    });

    map<char, int> votes;
    for (int i = 0; i < K; i++)
    {
        Point p = points[i];
        cout << "Neighbour (" << p.x << ", " << p.y << ") is " << p.label << endl;
        votes[p.label]++;
    }
    char winner = votes['A'] > votes['B'] ? 'A' : 'B';
    cout << "Point (" << x << ", " << y << ") belongs to " << winner << endl;
    return 0;
}

/*
OUTPUT
------
Neighbour (6, 6) is B
Neighbour (7, 6) is B
Neighbour (6, 7) is B
Point (5, 5) belongs to B
*/
