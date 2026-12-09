#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// Split "a.b.c.d" into 4 numbers. Returns false if it is not a valid IPv4 address.
bool parseIp(const string& ip, vector<int>& octets) {
    stringstream ss(ip);
    string part;
    while (getline(ss, part, '.')) {
        if (part.empty()) return false;

        int value = -1;
        size_t used = 0;
        try {
            value = stoi(part, &used);
        } catch (...) {
            return false;
        }

        if (used != part.size() || value < 0 || value > 255) return false;
        octets.push_back(value);
    }
    return octets.size() == 4;
}

int main() {
    string ip;
    cout << "Enter IPv4 address: ";
    cin >> ip;

    vector<int> o;
    if (!parseIp(ip, o)) {
        cout << "Invalid IPv4 address\n";
        return 1;
    }

    // The class depends only on the first octet
    int first = o[0];
    string cls, mask;
    if (first <= 127) {
        cls = "A";
        mask = "255.0.0.0";
    } else if (first <= 191) {
        cls = "B";
        mask = "255.255.0.0";
    } else if (first <= 223) {
        cls = "C";
        mask = "255.255.255.0";
    } else if (first <= 239) {
        cls = "D (multicast)";
        mask = "Not applicable";
    } else {
        cls = "E (experimental/reserved)";
        mask = "Not applicable";
    }
    cout << "Class: " << cls << "\nDefault classful mask: " << mask << '\n';

    // Private ranges: 10.x.x.x, 172.16-31.x.x, 192.168.x.x
    bool isPrivate = (first == 10) ||
                     (first == 172 && o[1] >= 16 && o[1] <= 31) ||
                     (first == 192 && o[1] == 168);
    if (isPrivate) {
        cout << "Private address range\n";
    } else {
        cout << "Not in the three RFC1918 private ranges (special-purpose ranges may still apply)\n";
    }

    if (first == 127) cout << "Loopback range\n";
    if (first == 169 && o[1] == 254) cout << "Link-local range\n";
}
