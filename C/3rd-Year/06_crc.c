/*
 * Program : Networks: CRC error detection
 * Idea    : Divide data by a generator using XOR. The remainder travels with the data; receiver must get remainder 0.
 * Time    : O(n x k)
 */

#include <stdio.h>
#include <string.h>

// Binary division using XOR. The remainder is saved in rem.
void divide(const char *bits, const char *gen, char *rem)
{
    char work[50];
    int n = strlen(bits), g = strlen(gen);
    strcpy(work, bits);

    for (int i = 0; i <= n - g; i++)
        if (work[i] == '1')                 // divide only when it starts with 1
            for (int j = 0; j < g; j++)
                work[i + j] = work[i + j] == gen[j] ? '0' : '1';    // XOR

    strcpy(rem, work + n - g + 1);          // the last g-1 bits
}

int main()
{
    const char *data = "1101011011", *gen = "10011";
    char frame[50], rem[50];

    // Sender: add g-1 zeros, divide, then replace the zeros by the remainder
    strcpy(frame, data);
    strcat(frame, "0000");
    divide(frame, gen, rem);
    strcpy(frame, data);
    strcat(frame, rem);
    printf("Data = %s, Generator = %s\n", data, gen);
    printf("CRC bits = %s\n", rem);
    printf("Frame sent = %s\n", frame);

    // Receiver: remainder must be all zeros
    divide(frame, gen, rem);
    printf("Receiver remainder = %s -> %s\n", rem, strchr(rem, '1') ? "Error" : "No error");

    frame[2] = frame[2] == '0' ? '1' : '0'; // damage one bit
    divide(frame, gen, rem);
    printf("After damage       = %s -> %s\n", rem, strchr(rem, '1') ? "Error" : "No error");
    return 0;
}

/*
OUTPUT
------
Data = 1101011011, Generator = 10011
CRC bits = 1110
Frame sent = 11010110111110
Receiver remainder = 0000 -> No error
After damage       = 1110 -> Error
*/
