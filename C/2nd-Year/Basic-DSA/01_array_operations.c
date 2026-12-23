/*
 * Program : Array insert, delete and traverse
 * Idea    : Insert shifts elements right. Delete shifts elements left.
 * Time    : O(n)
 */

#include <stdio.h>
#define MAX 10

int a[MAX] = {10, 20, 30, 40};
int n = 4;                          // elements used right now

void display()
{
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

void insert(int pos, int value)
{
    if (n == MAX || pos < 0 || pos > n)
    {
        printf("Cannot insert\n");
        return;
    }
    for (int i = n; i > pos; i--)   // shift right, starting from the end
        a[i] = a[i - 1];
    a[pos] = value;
    n++;
}

void delete_at(int pos)
{
    if (pos < 0 || pos >= n)
    {
        printf("Cannot delete\n");
        return;
    }
    for (int i = pos; i < n - 1; i++)   // shift left to fill the gap
        a[i] = a[i + 1];
    n--;
}

int main()
{
    printf("Start:              ");
    display();
    insert(2, 25);
    printf("Insert 25 at 2:     ");
    display();
    delete_at(0);
    printf("Delete at index 0:  ");
    display();
    return 0;
}

/*
OUTPUT
------
Start:              10 20 30 40
Insert 25 at 2:     10 20 25 30 40
Delete at index 0:  20 25 30 40
*/
