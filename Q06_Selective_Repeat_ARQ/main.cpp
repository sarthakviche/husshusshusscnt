#include <algorithm>
#include <iostream>
using namespace std;

int main() {
    int total = 0, window = 0;
    double Tt = 0, Tp = 0;

    cout << "Number of frames: ";
    cin >> total;
    cout << "Window size: ";
    cin >> window;
    cout << "Tt: ";
    cin >> Tt;
    cout << "Tp: ";
    cin >> Tp;

    if (total <= 0 || window <= 0 || Tt < 0 || Tp < 0) {
        cout << "Invalid input\n";
        return 1;
    }

    double now = 0;  // current time

    for (int base = 0; base < total; base += window) {
        int end = min(base + window, total);  // one past the last frame in this window
        cout << "\nPeer-to-peer sender window " << base << " to " << end - 1 << '\n';

        // Send the frames; each one has its own timer
        for (int i = base; i < end; i++) {
            double sendTime = now + (i - base) * Tt;
            cout << "Frame " << i << ": send=" << sendTime
                 << ", individual timer expiry=" << sendTime + Tt + 2 * Tp << '\n';
        }

        // Ideal link: every frame gets its own ACK (no losses)
        for (int i = base; i < end; i++) {
            cout << "ACK " << i << ": received\n";
        }

        now += (end - base) * Tt + 2 * Tp;
    }

    cout << "\nAll individually acknowledged frames delivered. Total simulated time: " << now << '\n';
}
