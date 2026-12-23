"""
Program : Networks: Go-Back-N sliding window
Idea    : Send up to N frames. If one is lost, go back and resend from that frame. Frame 3 is lost once here.
Time    : O(n)
"""

total, window = 6, 3
lost_frame = 3
base = 1                            # oldest frame without an ACK
sent = 0

while base <= total:
    last = min(base + window - 1, total)
    print(f"Send frames {base} to {last}")
    sent += last - base + 1

    next_base = last + 1
    for f in range(base, last + 1):
        if f == lost_frame:
            print(f"  Frame {f} lost! Go back to {f}")
            next_base = f           # resend from here
            lost_frame = None       # it is lost only once
            break
        print("  ACK", f)
    base = next_base

print(f"Done. {total} frames needed {sent} transmissions")

"""
OUTPUT
------
Send frames 1 to 3
  ACK 1
  ACK 2
  Frame 3 lost! Go back to 3
Send frames 3 to 5
  ACK 3
  ACK 4
  ACK 5
Send frames 6 to 6
  ACK 6
Done. 6 frames needed 7 transmissions
"""
