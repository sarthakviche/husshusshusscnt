#include <algorithm>
#include <iostream>
using namespace std;

int main() {
    int total = 0, window = 0;
    double Tt = 0, Tp = 0;

    cout << "Number of frames: ";
    cin >> total;
    cout << "Sender window size N: ";
    cin >> window;
    cout << "Transmission time Tt: ";
    cin >> Tt;
    cout << "Propagation time Tp: ";
    cin >> Tp;

    if (total <= 0 || window <= 0 || Tt < 0 || Tp < 0) {
        cout << "Invalid input\n";
        return 1;
    }

    double now = 0;  // current time
    int base = 0;    // first frame of the current window

    cout << "\nGo-Back-N simulation (no losses assumed)\n";

    while (base < total) {
        int end = min(base + window, total);  // one past the last frame in this window
        cout << "Sender window [" << base << ".." << end - 1 << "] starts at t=" << now << "\n";

        // Send every frame in the window, one after another
        for (int f = base; f < end; f++) {
            double sendTime = now + (f - base) * Tt;
            double timerEnd = sendTime + Tt + 2 * Tp;
            cout << "  Send frame " << f << " at " << sendTime
                 << ", timer expires at " << timerEnd << "\n";
        }

        // Receiver accepts them in order and sends one cumulative ACK
        double ackTime = now + (end - base) * Tt + 2 * Tp;
        cout << "Receiver accepts in-order frames " << base << " to " << end - 1
             << "; cumulative ACK " << end << " at " << ackTime << "\n";

        now = ackTime;
        base = end;
    }

    cout << "All frames acknowledged. Total simulated time: " << now << '\n';
}
