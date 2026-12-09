#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

vector<unsigned char> b;  // the packet bytes

// Print 6 bytes starting at position p as a MAC address
void printMac(int p) {
    for (int i = 0; i < 6; i++) {
        if (i > 0) cout << ":";
        cout << hex << setw(2) << setfill('0') << (int)b[p + i];
    }
    cout << dec;
}

// Read a 16-bit number from two bytes (big-endian, as used on the network)
int read16(int p) {
    return (b[p] << 8) | b[p + 1];
}

int main() {
    cout << "Enter packet bytes as hex pairs separated by spaces "
         << "(Ethernet frame, minimum 14 bytes):\n";
    string line;
    getline(cin, line);
    if (line.empty()) getline(cin, line);

    // Convert "00 1a ff ..." into bytes
    stringstream ss(line);
    string hexByte;
    while (ss >> hexByte) {
        if (hexByte.size() != 2 || !isxdigit((unsigned char)hexByte[0]) ||
            !isxdigit((unsigned char)hexByte[1])) {
            cout << "Invalid hex byte: " << hexByte << '\n';
            return 1;
        }
        b.push_back((unsigned char)stoi(hexByte, nullptr, 16));
    }
    int size = b.size();
    if (size < 14) {
        cout << "Frame too short for Ethernet II header\n";
        return 1;
    }

    // Ethernet header: destination MAC (0-5), source MAC (6-11), type (12-13)
    cout << "Ethernet destination MAC: ";
    printMac(0);
    cout << "\nEthernet source MAC: ";
    printMac(6);
    int type = read16(12);
    cout << "\nEtherType: 0x" << hex << type << dec << '\n';

    if (type == 0x0806) {
        cout << "Payload is ARP\n";
        return 0;
    }
    if (type != 0x0800) {
        cout << "Non-IPv4 EtherType / other Ethernet payload\n";
        return 0;
    }

    // IPv4 header starts at byte 14
    int ip = 14;
    if (size < ip + 20) {
        cout << "Truncated IPv4 header\n";
        return 0;
    }
    int ipLen = (b[ip] & 15) * 4;  // header length is stored in 4-byte units
    if (ipLen < 20 || size < ip + ipLen) {
        cout << "Invalid/truncated IPv4 header\n";
        return 0;
    }

    cout << "IPv4 source: " << (int)b[ip + 12] << '.' << (int)b[ip + 13] << '.'
         << (int)b[ip + 14] << '.' << (int)b[ip + 15];
    cout << "\nIPv4 destination: " << (int)b[ip + 16] << '.' << (int)b[ip + 17] << '.'
         << (int)b[ip + 18] << '.' << (int)b[ip + 19];

    int protocol = b[ip + 9];
    cout << "\nIPv4 header length: " << ipLen << "\nProtocol: " << protocol;
    if (protocol == 6) cout << " (TCP)";
    else if (protocol == 17) cout << " (UDP)";
    else cout << " (other)";
    cout << '\n';

    // TCP or UDP header follows the IPv4 header
    int t = ip + ipLen;
    if (protocol == 6 && size >= t + 20) {
        cout << "TCP source port: " << read16(t)
             << "\nTCP destination port: " << read16(t + 2)
             << "\nTCP header length: " << (b[t + 12] >> 4) * 4 << '\n';
    } else if (protocol == 17 && size >= t + 8) {
        cout << "UDP source port: " << read16(t)
             << "\nUDP destination port: " << read16(t + 2)
             << "\nUDP length: " << read16(t + 4) << '\n';
    }
}
