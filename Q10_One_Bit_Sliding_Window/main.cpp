#include <iostream>
using namespace std;

int main() {
    int n = 0;
    double Tt = 0, Tp = 0;

    cout << "Number of frames: ";
    cin >> n;
    cout << "Tt: ";
    cin >> Tt;
    cout << "Tp: ";
    cin >> Tp;

    if (n <= 0 || Tt < 0 || Tp < 0) {
        cout << "Invalid input\n";
        return 1;
    }

    int seq = 0;     // sequence number is only 1 bit: 0 or 1
    double time = 0;

    for (int i = 0; i < n; i++) {
        cout << "Frame " << i + 1 << " | seq=" << seq << " | outstanding=1 | transmitted=yes\n";

        double ackTime = time + Tt + 2 * Tp;
        cout << "Timer starts at " << time << ", ACK " << seq << " received at " << ackTime << '\n';
        cout << "Outstanding=0, acknowledged=yes\n";

        time = ackTime;
        seq = 1 - seq;  // flip 0 <-> 1
    }

    cout << "Total time: " << time << '\n';
}
