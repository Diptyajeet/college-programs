/*
 * Program : Networks: CRC error detection
 * Idea    : Divide data by a generator using XOR. The remainder travels with the data; receiver must get remainder 0.
 * Time    : O(n x k)
 */

#include <iostream>
#include <string>
using namespace std;

// Binary division using XOR. Returns the remainder.
string divide(string bits, const string &gen)
{
    size_t g = gen.size();
    for (size_t i = 0; i + g <= bits.size(); i++)
        if (bits[i] == '1')                 // divide only when it starts with 1
            for (size_t j = 0; j < g; j++)
                bits[i + j] = bits[i + j] == gen[j] ? '0' : '1';    // XOR
    return bits.substr(bits.size() - g + 1);    // the last g-1 bits
}

string result(const string &rem)
{
    return rem.find('1') == string::npos ? "No error" : "Error";
}

int main()
{
    string data = "1101011011", gen = "10011";

    // Sender: add g-1 zeros and divide. The remainder is the CRC.
    string crc = divide(data + string(gen.size() - 1, '0'), gen);
    string frame = data + crc;
    cout << "Data = " << data << ", Generator = " << gen << endl;
    cout << "CRC bits = " << crc << endl;
    cout << "Frame sent = " << frame << endl;

    // Receiver: remainder must be all zeros
    string rem = divide(frame, gen);
    cout << "Receiver remainder = " << rem << " -> " << result(rem) << endl;

    frame[2] = frame[2] == '0' ? '1' : '0';     // damage one bit
    rem = divide(frame, gen);
    cout << "After damage       = " << rem << " -> " << result(rem) << endl;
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
