"""
Program : Neural network: perceptron learns the AND gate
Idea    : If the answer is wrong, move the weights a little towards the right answer.
Time    : O(epochs x samples)
"""

data = [(0, 0, 0), (0, 1, 0), (1, 0, 0), (1, 1, 1)]     # a, b, a AND b
w1 = w2 = bias = 0                  # learning rate is 1


def predict(a, b):
    return 1 if w1 * a + w2 * b + bias >= 0 else 0


for epoch in range(1, 21):
    errors = 0
    for a, b, target in data:
        error = target - predict(a, b)      # 0 means correct
        w1 += error * a
        w2 += error * b
        bias += error
        if error != 0:
            errors += 1
    print(f"Epoch {epoch}: errors = {errors}")
    if errors == 0:
        break                       # it has learned everything

print(f"w1 = {w1}, w2 = {w2}, bias = {bias}")
for a, b, _ in data:
    print(a, "AND", b, "=", predict(a, b))

"""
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
"""
