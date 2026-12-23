#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    string seed = "tgvndjps";
    int start = 1404;
    int length = 16;

    int step = 0;
    while (true) {
        if (seed.length() >= start + length) {
            break;
        }

        string sub = seed.substr(step, step+1);
        reverse(sub.begin(), sub.end());
        seed += sub;

        step++;
    }

    cout << "Password is: " << seed.substr(start-1, length) << endl;

    return 0;
}