/*
 * Program : Command line arguments
 * Idea    : main can receive words typed after the program name. argc = how many, argv = the words.
 * Time    : O(n)
 */

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Declared here, because argv may point to it until the program ends
    char *sample[] = {"app", "10", "20", "30"};

    // argv[0] is the program itself, so real arguments start from 1
    if (argc < 2)
    {
        printf("No numbers given. Try: ./app 10 20 30\n");
        printf("Using sample values 10 20 30\n");
        argc = 4;
        argv = sample;
    }

    int sum = 0;
    for (int i = 1; i < argc; i++)
    {
        printf("Argument %d = %s\n", i, argv[i]);
        sum += atoi(argv[i]);           // arguments are text: convert to int
    }
    printf("Sum = %d\n", sum);
    return 0;
}

/*
OUTPUT
------
No numbers given. Try: ./app 10 20 30
Using sample values 10 20 30
Argument 1 = 10
Argument 2 = 20
Argument 3 = 30
Sum = 60
*/
