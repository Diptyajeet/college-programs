/*
 * Program : Networks: subnet calculator
 * Idea    : network = IP AND mask, broadcast = network OR (NOT mask).
 * Time    : O(1)
 */

#include <stdio.h>

// An IP address is really one 32-bit number. Print it 8 bits at a time.
void print_ip(const char *name, unsigned int ip)
{
    printf("%-14s %u.%u.%u.%u\n", name,
           (ip >> 24) & 255, (ip >> 16) & 255, (ip >> 8) & 255, ip & 255);
}

int main()
{
    int a = 192, b = 168, c = 10, d = 77;
    int prefix = 26;                // /26 means 26 network bits (use 1 to 30)

    unsigned int ip = ((unsigned)a << 24) | (b << 16) | (c << 8) | d;
    unsigned int mask = 0xFFFFFFFFu << (32 - prefix);
    unsigned int network = ip & mask;
    unsigned int broadcast = network | ~mask;

    print_ip("IP address", ip);
    print_ip("Subnet mask", mask);
    print_ip("Network", network);
    print_ip("First host", network + 1);
    print_ip("Last host", broadcast - 1);
    print_ip("Broadcast", broadcast);
    printf("Usable hosts   %u\n", broadcast - network - 1);
    return 0;
}

/*
OUTPUT
------
IP address     192.168.10.77
Subnet mask    255.255.255.192
Network        192.168.10.64
First host     192.168.10.65
Last host      192.168.10.126
Broadcast      192.168.10.127
Usable hosts   62
*/
