#include <iostream>
#include <algorithm>

using namespace std;

int findStep(int initialLength, long index) {
    if (index<=initialLength) return 0;

    long target = index - initialLength, step=0;
    while (true) {
        if ((step*(step+1))/2 >= target) {
            return step;
        }
        step++;
    }
}

int findIndex(long index, int l) {
    long step=10000;
    while (step > 0 && index > l) {
        step = findStep(l, index);
        int offset = (l + ((long long)(step*(step+1))/2)) - index + 1;
        index = step + offset - 1;
    }

    return index;
}

int main() {
    string seed = "tgvndjps";
    long start = 100000000000000 + 1404;
    int length = 16;

    string pass = "";
    for (long i=start; i<start+length; i++) {
        int idx = findIndex(i, seed.length());
        pass += (seed[idx - 1]);
    }
    cout << "Pass phrase is: " << pass << endl;

    return 0;
}

// vgnvpjdstvgdnvpp
