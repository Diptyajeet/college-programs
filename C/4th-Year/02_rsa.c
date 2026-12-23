/*
 * Program : Cryptography: RSA
 * Idea    : Public key (e, n) locks, private key (d, n) unlocks. Tiny primes are used only for learning.
 * Time    : O(log e) per encryption
 */

#include <stdio.h>

int gcd(int a, int b)
{
    return b == 0 ? a : gcd(b, a % b);
}

// (base ^ power) % mod, without making huge numbers
long long power_mod(long long base, int power, int mod)
{
    long long result = 1;
    base %= mod;
    while (power > 0)
    {
        if (power % 2 == 1)
            result = result * base % mod;
        base = base * base % mod;
        power /= 2;
    }
    return result;
}

int main()
{
    int p = 61, q = 53;             // two primes (real RSA uses huge primes)
    int n = p * q;
    int phi = (p - 1) * (q - 1);

    int e = 2;
    while (gcd(e, phi) != 1)        // e must have no common factor with phi
        e++;
    int d = 1;
    while (d * e % phi != 1)        // d is the inverse of e
        d++;

    int message = 65;
    int cipher = (int)power_mod(message, e, n);
    int plain = (int)power_mod(cipher, d, n);

    printf("Public key  (e, n) = (%d, %d)\n", e, n);
    printf("Private key (d, n) = (%d, %d)\n", d, n);
    printf("Message = %d\nEncrypted = %d\nDecrypted = %d\n", message, cipher, plain);
    return 0;
}

/*
OUTPUT
------
Public key  (e, n) = (7, 3233)
Private key (d, n) = (1783, 3233)
Message = 65
Encrypted = 1317
Decrypted = 65
*/
