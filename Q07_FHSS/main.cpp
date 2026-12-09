#include <iostream>
#include <random>
using namespace std;

int main() {
    int channels = 0, hops = 0, seed = 0;

    cout << "Number of frequency channels: ";
    cin >> channels;
    cout << "Number of hops: ";
    cin >> hops;
    cout << "Random seed (integer): ";
    cin >> seed;

    if (channels < 2 || hops <= 0) {
        cout << "Invalid input\n";
        return 1;
    }

    // Same seed gives the same hop sequence (sender and receiver share it)
    mt19937 rng(seed);
    uniform_int_distribution<int> pickChannel(0, channels - 1);

    cout << "Hop sequence:\n";
    for (int slot = 1; slot <= hops; slot++) {
        cout << "Time slot " << slot << " -> Channel " << pickChannel(rng) << '\n';
    }
}
