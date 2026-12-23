/*
 * Program : OS: Optimal page replacement
 * Idea    : Remove the page that will not be needed for the longest time. No method can have fewer faults.
 * Time    : O(n^2 x frames)
 */

#include <stdio.h>
#define FRAMES 3

int pages[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
int n = sizeof(pages) / sizeof(pages[0]);

// Index where the page is needed next, or n if it is never needed again
int next_use(int page, int from)
{
    for (int i = from; i < n; i++)
        if (pages[i] == page)
            return i;
    return n;
}

int main()
{
    int frame[FRAMES], used = 0, faults = 0;

    printf("Frames = %d\n", FRAMES);
    for (int i = 0; i < n; i++)
    {
        int found = 0;
        for (int f = 0; f < used; f++)
            if (frame[f] == pages[i])
                found = 1;

        if (!found)
        {
            faults++;
            if (used < FRAMES)
                frame[used++] = pages[i];       // there is still a free frame
            else
            {
                int victim = 0;                 // needed last, so remove it
                for (int f = 1; f < FRAMES; f++)
                    if (next_use(frame[f], i + 1) > next_use(frame[victim], i + 1))
                        victim = f;
                frame[victim] = pages[i];
            }
        }
        printf("Page %d: %s ", pages[i], found ? "hit  " : "fault");
        for (int f = 0; f < used; f++)
            printf(" %d", frame[f]);
        printf("\n");
    }
    printf("Optimal page faults = %d\n", faults);
    printf("(FIFO needs 10 and LRU needs 9 for the same pages)\n");
    // A real OS cannot know the future. Optimal is used to judge other methods.
    return 0;
}

/*
OUTPUT
------
Frames = 3
Page 7: fault  7
Page 0: fault  7 0
Page 1: fault  7 0 1
Page 2: fault  2 0 1
Page 0: hit    2 0 1
Page 3: fault  2 0 3
Page 0: hit    2 0 3
Page 4: fault  2 4 3
Page 2: hit    2 4 3
Page 3: hit    2 4 3
Page 0: fault  2 0 3
Page 3: hit    2 0 3
Page 2: hit    2 0 3
Optimal page faults = 7
(FIFO needs 10 and LRU needs 9 for the same pages)
*/
