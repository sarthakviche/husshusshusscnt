#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool isPowerOfTwo(int x) {
    return (x & (x - 1)) == 0;
}

int main() {
    string data;
    cout << "Enter 16 data bits: ";
    cin >> data;
    if (data.size() != 16 || data.find_first_not_of("01") != string::npos) {
        cout << "Please enter exactly 16 binary bits.\n";
        return 1;
    }

    int n = 21;               // 16 data bits + 5 parity bits
    vector<int> a(n + 1, 0);  // a[1] .. a[n]; index 0 is not used

    // Data bits go in every position that is NOT a power of 2
    int k = 0;
    for (int pos = 1; pos <= n; pos++) {
        if (!isPowerOfTwo(pos)) {
            a[pos] = data[k] - '0';
            k++;
        }
    }

    // Parity bits sit at positions 1, 2, 4, 8, 16 (even parity)
    for (int p = 1; p <= n; p *= 2) {
        int parity = 0;
        for (int i = 1; i <= n; i++) {
            if ((i & p) && i != p) parity ^= a[i];
        }
        a[p] = parity;
    }

    cout << "Hamming code (even parity): ";
    for (int i = 1; i <= n; i++) cout << a[i];

    string received;
    cout << "\nEnter received " << n << "-bit codeword: ";
    cin >> received;
    if (received.size() != (size_t)n || received.find_first_not_of("01") != string::npos) {
        cout << "Invalid codeword.\n";
        return 1;
    }
    for (int i = 1; i <= n; i++) a[i] = received[i - 1] - '0';

    // Recheck every parity group; the failed groups add up to the error position
    int syndrome = 0;
    for (int p = 1; p <= n; p *= 2) {
        int parity = 0;
        for (int i = 1; i <= n; i++) {
            if (i & p) parity ^= a[i];
        }
        if (parity) syndrome += p;
    }

    cout << "Syndrome position: " << syndrome << '\n';
    if (syndrome > 0 && syndrome <= n) {
        a[syndrome] ^= 1;  // flip the wrong bit
        cout << "Single-bit error corrected.\n";
    } else {
        cout << "No single-bit error detected.\n";
    }

    cout << "Corrected codeword: ";
    for (int i = 1; i <= n; i++) cout << a[i];

    cout << "\nRecovered data: ";
    for (int i = 1; i <= n; i++) {
        if (!isPowerOfTwo(i)) cout << a[i];
    }
    cout << '\n';
}
