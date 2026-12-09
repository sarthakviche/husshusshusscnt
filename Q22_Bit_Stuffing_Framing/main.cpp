#include <iostream>
#include <string>
using namespace std;

int main() {
    const string FLAG = "01111110";  // marks the start and end of a frame

    string data;
    cout << "Enter binary payload: ";
    cin >> data;
    if (data.find_first_not_of("01") != string::npos) {
        cout << "Binary data only\n";
        return 1;
    }

    // Stuffing: after five 1s in a row, insert a 0 so the data never looks like a flag
    string frame = FLAG;
    int ones = 0;
    for (char c : data) {
        frame += c;
        if (c == '1') {
            ones++;
            if (ones == 5) {
                frame += '0';
                ones = 0;
            }
        } else {
            ones = 0;
        }
    }
    frame += FLAG;
    cout << "Stuffed frame: " << frame << '\n';

    // Destuffing: skip both flags, and drop the 0 that follows every five 1s
    string decoded;
    ones = 0;
    for (size_t i = FLAG.size(); i + FLAG.size() < frame.size(); i++) {
        char c = frame[i];
        decoded += c;
        if (c == '1') {
            ones++;
            if (ones == 5) {
                i++;  // skip the stuffed 0
                ones = 0;
            }
        } else {
            ones = 0;
        }
    }
    cout << "Destuffed data: " << decoded << '\n';
}
