#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

// Turn the 4 octets into one 32-bit number
unsigned long ipToNumber(const vector<int>& o) {
    return ((unsigned long)o[0] << 24) | ((unsigned long)o[1] << 16) |
           ((unsigned long)o[2] << 8) | o[3];
}

// Turn a 32-bit number back into "a.b.c.d"
string numberToIp(unsigned long x) {
    return to_string((x >> 24) & 255) + "." + to_string((x >> 16) & 255) + "." +
           to_string((x >> 8) & 255) + "." + to_string(x & 255);
}

int main() {
    string ip;
    int prefix = 0, subnets = 0;

    cout << "Enter network IPv4 address: ";
    cin >> ip;
    cout << "Enter existing prefix length (e.g. 24): ";
    cin >> prefix;
    cout << "How many equal-size subnets required? ";
    cin >> subnets;

    // Split the address into 4 numbers
    vector<int> o;
    string part;
    stringstream ss(ip);
    while (getline(ss, part, '.')) {
        int value = -1;
        try {
            value = stoi(part);
        } catch (...) {
        }
        if (value < 0 || value > 255) {
            cout << "Invalid IP\n";
            return 1;
        }
        o.push_back(value);
    }
    if (o.size() != 4 || prefix < 0 || prefix > 30 || subnets < 1) {
        cout << "Invalid input\n";
        return 1;
    }

    // Borrow enough host bits so that 2^extra >= subnets
    int extra = 0;
    while ((1 << extra) < subnets) extra++;
    int newPrefix = prefix + extra;
    if (newPrefix > 30) {
        cout << "Not enough host bits for this many usable subnets.\n";
        return 1;
    }

    unsigned long mask = 0;
    if (newPrefix > 0) mask = (0xFFFFFFFFUL << (32 - newPrefix)) & 0xFFFFFFFFUL;
    unsigned long network = ipToNumber(o) & mask;
    unsigned long blockSize = 1UL << (32 - newPrefix);  // addresses in each subnet

    cout << "New prefix: /" << newPrefix << "\nSubnet mask: " << numberToIp(mask) << "\n";
    cout << "Subnets allocated (equal size):\n";
    for (int i = 0; i < subnets; i++) {
        unsigned long first = network + i * blockSize;  // network address
        unsigned long last = first + blockSize - 1;     // broadcast address
        cout << "Subnet " << i + 1 << ": Network " << numberToIp(first)
             << ", First host " << numberToIp(first + 1)
             << ", Last host " << numberToIp(last - 1)
             << ", Broadcast " << numberToIp(last) << '\n';
    }
    cout << "Note: the address entered is treated as the parent network "
         << "after applying its prefix.\n";
}
