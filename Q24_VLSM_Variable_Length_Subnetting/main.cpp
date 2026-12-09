#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Subnet {
    int id;               // original order the user entered
    int hosts;            // usable hosts needed
    int prefix;           // prefix length, e.g. 26 for /26
    unsigned long block;  // total addresses in the subnet
    unsigned long network;
};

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

// Used by sort(): bigger subnets first
bool biggerFirst(const Subnet& x, const Subnet& y) {
    return x.block > y.block;
}

int main() {
    string ip;
    int parentPrefix = 0;
    cout << "Parent network IPv4: ";
    cin >> ip;
    cout << "Parent prefix: ";
    cin >> parentPrefix;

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
    if (o.size() != 4 || parentPrefix < 0 || parentPrefix > 30) {
        cout << "Invalid network/prefix\n";
        return 1;
    }

    int n = 0;
    cout << "Number of subnets: ";
    cin >> n;
    if (n <= 0) return 1;

    vector<Subnet> subnets(n);
    for (int i = 0; i < n; i++) {
        subnets[i].id = i + 1;
        cout << "Required usable hosts for subnet " << i + 1 << ": ";
        cin >> subnets[i].hosts;
        if (subnets[i].hosts < 1) return 1;

        // Find the smallest block with room for the hosts (minus 2 for network + broadcast)
        int hostBits = 0;
        while (((1 << hostBits) - 2) < subnets[i].hosts) hostBits++;
        subnets[i].prefix = 32 - hostBits;
        subnets[i].block = 1UL << hostBits;
    }

    // Place the biggest subnets first so every block lines up on its own size
    sort(subnets.begin(), subnets.end(), biggerFirst);

    unsigned long parentMask = (0xFFFFFFFFUL << (32 - parentPrefix)) & 0xFFFFFFFFUL;
    unsigned long start = ipToNumber(o) & parentMask;
    unsigned long end = start + (1UL << (32 - parentPrefix));
    unsigned long next = start;  // next free address

    for (Subnet& s : subnets) {
        next = ((next + s.block - 1) / s.block) * s.block;  // round up to a block boundary
        s.network = next;
        next += s.block;
        if (next > end) {
            cout << "Requested subnets do not fit in parent block.\n";
            return 1;
        }
    }

    cout << "VLSM allocation (largest host requirement first):\n";
    for (const Subnet& s : subnets) {
        unsigned long mask = (0xFFFFFFFFUL << (32 - s.prefix)) & 0xFFFFFFFFUL;
        cout << "Subnet " << s.id << " hosts=" << s.hosts << " /" << s.prefix
             << " mask=" << numberToIp(mask)
             << " network=" << numberToIp(s.network)
             << " first=" << numberToIp(s.network + 1)
             << " last=" << numberToIp(s.network + s.block - 2)
             << " broadcast=" << numberToIp(s.network + s.block - 1) << '\n';
    }
}
