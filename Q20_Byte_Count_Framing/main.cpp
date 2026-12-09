#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n = 0;
    cout << "Number of frames: ";
    cin >> n;
    if (n <= 0) return 1;

    cin.ignore();  // skip the newline left after reading n
    vector<string> frames(n);
    for (int i = 0; i < n; i++) {
        cout << "Payload for frame " << i + 1 << ": ";
        getline(cin, frames[i]);
    }

    // Each frame starts with a count of how many characters it holds
    cout << "Transmitted byte-count frames:\n";
    for (const string& payload : frames) {
        cout << payload.size() + 1 << ":" << payload << '\n';
    }
    cout << "(Count includes the one-byte count field "
         << "in this simplified character demonstration.)\n";
}
