#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

vector<int> b;  // the frame bytes

// Print 6 bytes starting at position p as a MAC address
void printMac(int p) {
    for (int i = 0; i < 6; i++) {
        if (i > 0) cout << ":";
        cout << hex << setw(2) << setfill('0') << b[p + i];
    }
    cout << dec;
}

int main() {
    cout << "Enter Ethernet frame bytes as hex pairs (spaces between bytes):\n";
    string line;
    getline(cin, line);
    if (line.empty()) getline(cin, line);

    // Convert "00 1a ff ..." into numbers
    stringstream ss(line);
    string hexByte;
    while (ss >> hexByte) {
        if (hexByte.size() != 2) {
            cout << "Each byte must be two hex digits\n";
            return 1;
        }
        if (!isxdigit((unsigned char)hexByte[0]) || !isxdigit((unsigned char)hexByte[1])) {
            cout << "Invalid hex\n";
            return 1;
        }
        b.push_back(stoi(hexByte, nullptr, 16));
    }
    if (b.size() < 14) {
        cout << "Frame must contain at least 14 bytes (Ethernet II header)\n";
        return 1;
    }

    // Ethernet header: destination MAC (0-5), source MAC (6-11), type/length (12-13)
    cout << "Destination MAC address: ";
    printMac(0);
    cout << "\nSource MAC address: ";
    printMac(6);

    int type = (b[12] << 8) | b[13];
    cout << "\nType/Length field: 0x" << hex << setw(4) << setfill('0') << type << dec;

    // 0x0600 and above is an EtherType; below that it is a length
    if (type >= 0x0600) cout << " (EtherType)";
    else cout << " (IEEE 802.3 length field)";

    if (type == 0x0800) cout << "\nPayload type: IPv4";
    else if (type == 0x0806) cout << "\nPayload type: ARP";
    else if (type == 0x86DD) cout << "\nPayload type: IPv6";
    cout << "\n";
}
