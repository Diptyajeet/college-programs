"""
Program : Networks: subnet calculator
Idea    : network = IP AND mask, broadcast = network OR (NOT mask).
Time    : O(1)
"""

def to_text(ip):
    """An IP address is really one 32-bit number. Show it 8 bits at a time."""
    return ".".join(str((ip >> shift) & 255) for shift in (24, 16, 8, 0))


address, prefix = "192.168.10.77", 26   # /26 means 26 network bits (use 1 to 30)

ip = 0
for part in address.split("."):
    ip = (ip << 8) | int(part)          # join the 4 parts into one number

mask = (0xFFFFFFFF << (32 - prefix)) & 0xFFFFFFFF   # keep only 32 bits
network = ip & mask
broadcast = network | (~mask & 0xFFFFFFFF)

print("IP address    ", to_text(ip))
print("Subnet mask   ", to_text(mask))
print("Network       ", to_text(network))
print("First host    ", to_text(network + 1))
print("Last host     ", to_text(broadcast - 1))
print("Broadcast     ", to_text(broadcast))
print("Usable hosts  ", broadcast - network - 1)
# Ready-made: import ipaddress

"""
OUTPUT
------
IP address     192.168.10.77
Subnet mask    255.255.255.192
Network        192.168.10.64
First host     192.168.10.65
Last host      192.168.10.126
Broadcast      192.168.10.127
Usable hosts   62
"""
