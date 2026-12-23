/*
 * Program : OS: FIFO and LRU page replacement
 * Idea    : FIFO removes the oldest page. LRU removes the page not used for the longest time.
 * Time    : O(n x frames)
 */

#include <stdio.h>
#define FRAMES 3

int pages[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
int n = sizeof(pages) / sizeof(pages[0]);

// use_lru = 0 for FIFO, 1 for LRU
int count_faults(int use_lru)
{
    int frame[FRAMES], time[FRAMES], faults = 0;
    for (int i = 0; i < FRAMES; i++)
    {
        frame[i] = -1;              // -1 = empty
        time[i] = -1;
    }

    for (int i = 0; i < n; i++)
    {
        int found = -1, oldest = 0;
        for (int f = 0; f < FRAMES; f++)
        {
            if (frame[f] == pages[i])
                found = f;
            if (time[f] < time[oldest])
                oldest = f;
        }
        if (found >= 0)             // hit: page is already in memory
        {
            if (use_lru)
                time[found] = i;    // LRU also remembers the last use
            continue;
        }
        frame[oldest] = pages[i];   // fault: replace the oldest page
        time[oldest] = i;
        faults++;
    }
    return faults;
}

int main()
{
    printf("Pages:");
    for (int i = 0; i < n; i++)
        printf(" %d", pages[i]);
    printf("\nFrames = %d\n", FRAMES);
    printf("FIFO page faults = %d\n", count_faults(0));
    printf("LRU page faults = %d\n", count_faults(1));
    return 0;
}

/*
OUTPUT
------
Pages: 7 0 1 2 0 3 0 4 2 3 0 3 2
Frames = 3
FIFO page faults = 10
LRU page faults = 9
*/
