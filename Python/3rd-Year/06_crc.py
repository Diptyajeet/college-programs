"""
Program : Networks: CRC error detection
Idea    : Divide data by a generator using XOR. The remainder travels with the data; receiver must get remainder 0.
Time    : O(n x k)
"""

def divide(bits, gen):
    """Binary division using XOR. Returns the remainder."""
    bits = list(bits)
    g = len(gen)
    for i in range(len(bits) - g + 1):
        if bits[i] == "1":                  # divide only when it starts with 1
            for j in range(g):
                bits[i + j] = "0" if bits[i + j] == gen[j] else "1"     # XOR
    return "".join(bits[-(g - 1):])         # the last g-1 bits


def result(rem):
    return "Error" if "1" in rem else "No error"


data, gen = "1101011011", "10011"

# Sender: add g-1 zeros and divide. The remainder is the CRC.
crc = divide(data + "0" * (len(gen) - 1), gen)
frame = data + crc
print(f"Data = {data}, Generator = {gen}")
print("CRC bits =", crc)
print("Frame sent =", frame)

# Receiver: remainder must be all zeros
rem = divide(frame, gen)
print("Receiver remainder =", rem, "->", result(rem))

damaged = frame[:2] + ("1" if frame[2] == "0" else "0") + frame[3:]     # flip one bit
rem = divide(damaged, gen)
print("After damage       =", rem, "->", result(rem))

"""
OUTPUT
------
Data = 1101011011, Generator = 10011
CRC bits = 1110
Frame sent = 11010110111110
Receiver remainder = 0000 -> No error
After damage       = 1110 -> Error
"""
