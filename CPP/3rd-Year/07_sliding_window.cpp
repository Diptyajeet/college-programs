/*
 * Program : Networks: Go-Back-N sliding window
 * Idea    : Send up to N frames. If one is lost, go back and resend from that frame. Frame 3 is lost once here.
 * Time    : O(n)
 */

#include <iostream>
#include <algorithm>
using namespace std;

int main()
{
    int total = 6, window = 3, lost_frame = 3;
    int base = 1;                   // oldest frame without an ACK
    int sent = 0;

    while (base <= total)
    {
        int last = min(base + window - 1, total);
        cout << "Send frames " << base << " to " << last << endl;
        sent += last - base + 1;

        int next = last + 1;
        for (int f = base; f <= last; f++)
        {
            if (f == lost_frame)
            {
                cout << "  Frame " << f << " lost! Go back to " << f << endl;
                next = f;           // resend from here
                lost_frame = -1;    // it is lost only once
                break;
            }
            cout << "  ACK " << f << endl;
        }
        base = next;
    }
    cout << "Done. " << total << " frames needed " << sent << " transmissions" << endl;
    return 0;
}

/*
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
*/
