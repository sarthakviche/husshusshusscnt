#include <iostream>
#include <string>
using namespace std;

int main() {
    string data, code;

    cout << "Enter data bits (e.g. 1011): ";
    cin >> data;
    cout << "Enter spreading code bits (e.g. 101): ";
    cin >> code;

    if (data.find_first_not_of("01") != string::npos || code.empty() ||
        code.find_first_not_of("01") != string::npos) {
        cout << "Binary input required\n";
        return 1;
    }

    int codeLen = code.size();

    // Spreading: XOR every data bit with every bit of the code
    string spread;
    for (char bit : data) {
        for (char chip : code) {
            spread += (bit == chip) ? '0' : '1';
        }
    }
    cout << "Spread sequence: " << spread;

    // De-spreading: XOR the received chips with the same code, then majority vote
    cout << "\nRecovered data: ";
    for (size_t i = 0; i < data.size(); i++) {
        int ones = 0;
        for (int j = 0; j < codeLen; j++) {
            if (spread[i * codeLen + j] != code[j]) ones++;
        }
        cout << (ones * 2 >= codeLen ? '1' : '0');
    }
    cout << '\n';
}
