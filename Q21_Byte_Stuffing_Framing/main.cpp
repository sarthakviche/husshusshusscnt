#include <iostream>
#include <string>
using namespace std;

int main() {
    const char FLAG = 'F';  // marks the start and end of a frame
    const char ESC = 'E';   // escape character

    string data;
    cout << "Enter payload (F=flag, E=escape): ";
    getline(cin, data);

    // Stuffing: put an ESC before every FLAG or ESC inside the payload
    string frame;
    frame += FLAG;
    for (char c : data) {
        if (c == FLAG || c == ESC) frame += ESC;
        frame += c;
    }
    frame += FLAG;
    cout << "Stuffed frame: " << frame << '\n';

    // Destuffing: skip the outer flags, and drop each ESC (keep the character after it)
    string decoded;
    for (size_t i = 1; i < frame.size() - 1; i++) {
        if (frame[i] == ESC) i++;
        decoded += frame[i];
    }
    cout << "Destuffed payload: " << decoded << '\n';
}
