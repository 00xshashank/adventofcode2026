#include <iostream>
#include <fstream>

using namespace std;

int main() {
    ifstream file("input.txt");
    string st, combined = "";

    while (getline(file, st)) {
        combined += st;
    }

    int current = 1, ub = combined.size();

    while (current <= ub) {
        int idx=current;
        string str = combined;

        while (idx<ub) {
            if (str[idx%current]=='?') {
                str[idx%current] = str[idx];                    
            }

            if (str[idx]=='?') {
                str[idx] = str[idx%current];
            }

            if (str[idx]!=str[idx%current]) {
                break;
            }

            idx++;
        }

        if (idx==ub) break;

        current++;
    }
    
    cout << "Total number of instructions: " << current << endl;

    return 0;
}