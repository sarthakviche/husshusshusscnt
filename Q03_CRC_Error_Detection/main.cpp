#include <iostream>
#include <string>
using namespace std;

string divideCRC(string bits, const string& generator) {
    string work = bits;
    for (size_t i = 0; i + generator.size() <= work.size(); ++i) {
        if (work[i] == '1')
            for (size_t j = 0; j < generator.size(); ++j)
                work[i+j] = (work[i+j] == generator[j]) ? '0' : '1';
    }
    return work.substr(work.size() - generator.size() + 1);
}
bool validBits(const string& s) {
    for (char c : s) if (c != '0' && c != '1') return false;
    return true;
}
int main() {
    string data, gen;
    cout << "Enter 16 data bits (two 8-bit ASCII characters): ";
    cin >> data;
    cout << "Enter generator bits (e.g. 10011): ";
    cin >> gen;
    if (data.size()!=16 || !validBits(data) || gen.size()<2 || !validBits(gen) || gen[0]!='1') {
        cout << "Invalid input. Data must be 16 bits; generator must be binary and start with 1.\n";
        return 1;
    }
    string padded = data + string(gen.size()-1, '0');
    string remainder = divideCRC(padded, gen);
    string codeword = data + remainder;
    cout << "CRC remainder: " << remainder << "\nTransmitted codeword: " << codeword << '\n';

    string received;
    cout << "Enter received codeword to check (or copy transmitted codeword): ";
    cin >> received;
    if (received.size()!=codeword.size() || !validBits(received)) {
        cout << "Invalid received codeword length/content.\n"; return 1;
    }
    string check = divideCRC(received, gen);
    cout << "Syndrome/remainder: " << check << '\n';
    cout << (check.find('1')==string::npos ? "No error detected.\n" : "Error detected.\n");
}
