/*
 * Program : Neural network: perceptron learns the AND gate
 * Idea    : If the answer is wrong, move the weights a little towards the right answer.
 * Time    : O(epochs x samples)
 */

#include <stdio.h>

int main()
{
    int input[4][2] = {{0, 0}, {0, 1}, {1, 0}, {1, 1}};
    int target[4] = {0, 0, 0, 1};   // AND gate
    int w1 = 0, w2 = 0, bias = 0;   // learning rate is 1

    for (int epoch = 1; epoch <= 20; epoch++)
    {
        int errors = 0;
        for (int i = 0; i < 4; i++)
        {
            int sum = w1 * input[i][0] + w2 * input[i][1] + bias;
            int output = sum >= 0 ? 1 : 0;
            int error = target[i] - output;     // 0 means correct
            w1 += error * input[i][0];
            w2 += error * input[i][1];
            bias += error;
            if (error != 0)
                errors++;
        }
        printf("Epoch %d: errors = %d\n", epoch, errors);
        if (errors == 0)
            break;                  // it has learned everything
    }

    printf("w1 = %d, w2 = %d, bias = %d\n", w1, w2, bias);
    for (int i = 0; i < 4; i++)
    {
        int sum = w1 * input[i][0] + w2 * input[i][1] + bias;
        printf("%d AND %d = %d\n", input[i][0], input[i][1], sum >= 0 ? 1 : 0);
    }
    return 0;
}

/*
OUTPUT
------
Epoch 1: errors = 2
Epoch 2: errors = 3
Epoch 3: errors = 3
Epoch 4: errors = 2
Epoch 5: errors = 1
Epoch 6: errors = 0
w1 = 2, w2 = 1, bias = -3
0 AND 0 = 0
0 AND 1 = 0
1 AND 0 = 0
1 AND 1 = 1
*/
