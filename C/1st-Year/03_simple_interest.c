/*
 * Program : Simple interest
 * Idea    : SI = (P x R x T) / 100.
 * Time    : O(1)
 */

#include <stdio.h>

int main()
{
    float principal, rate, time;

    printf("Enter principal, rate and time: ");
    scanf("%f %f %f", &principal, &rate, &time);

    float interest = (principal * rate * time) / 100;

    printf("Simple interest = %.2f\n", interest);
    printf("Total amount = %.2f\n", principal + interest);
    return 0;
}

/*
OUTPUT
------
Enter principal, rate and time: 1000 5 2
Simple interest = 100.00
Total amount = 1100.00
*/
