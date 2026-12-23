/*
 * Program : Neural network: perceptron learns the AND gate
 * Idea    : If the answer is wrong, move the weights a little towards the right answer.
 * Time    : O(epochs x samples)
 */

#include <iostream>
using namespace std;

class Perceptron
{
    int w1 = 0, w2 = 0, bias = 0;   // learning rate is 1

public:
    int predict(int a, int b) { return w1 * a + w2 * b + bias >= 0 ? 1 : 0; }

    // Returns true if the answer was already correct
    bool learn(int a, int b, int target)
    {
        int error = target - predict(a, b);     // 0 means correct
        w1 += error * a;
        w2 += error * b;
        bias += error;
        return error == 0;
    }

    void print()
    {
        cout << "w1 = " << w1 << ", w2 = " << w2 << ", bias = " << bias << endl;
    }
};

int main()
{
    int data[4][3] = {{0, 0, 0}, {0, 1, 0}, {1, 0, 0}, {1, 1, 1}};  // a, b, a AND b
    Perceptron p;

    for (int epoch = 1; epoch <= 20; epoch++)
    {
        int errors = 0;
        for (auto &row : data)
            if (!p.learn(row[0], row[1], row[2]))
                errors++;
        cout << "Epoch " << epoch << ": errors = " << errors << endl;
        if (errors == 0)
            break;                  // it has learned everything
    }

    p.print();
    for (auto &row : data)
        cout << row[0] << " AND " << row[1] << " = " << p.predict(row[0], row[1]) << endl;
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
