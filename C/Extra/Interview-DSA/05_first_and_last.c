/*
 * Program : First and last position using binary search
 * Idea    : When the key is found, save it and KEEP searching on the left (first) or right (last).
 * Time    : O(log n)
 */

#include <stdio.h>

// find_first = 1 gives the first position, 0 gives the last
int find(int a[], int n, int key, int find_first)
{
    int low = 0, high = n - 1, answer = -1;
    while (low <= high)
    {
        int mid = low + (high - low) / 2;
        if (a[mid] == key)
        {
            answer = mid;           // save it, but do not stop
            if (find_first)
                high = mid - 1;
            else
                low = mid + 1;
        }
        else if (a[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }
    return answer;
}

int main()
{
    int a[] = {1, 2, 4, 4, 4, 7, 9}, n = 7, key = 4;
    int first = find(a, n, key, 1), last = find(a, n, key, 0);
    printf("Array: 1 2 4 4 4 7 9\n");
    printf("First position of %d = %d\n", key, first);
    printf("Last position of %d = %d\n", key, last);
    printf("Count = %d\n", first == -1 ? 0 : last - first + 1);
    return 0;
}

/*
OUTPUT
------
Array: 1 2 4 4 4 7 9
First position of 4 = 2
Last position of 4 = 4
Count = 3
*/
