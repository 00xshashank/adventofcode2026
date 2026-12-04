#include <iostream>
#include <fstream>

using namespace std;

int main() {
    ifstream file("input.txt");
    string st;

    int total = 0;
    while (getline(file, st)) {
        int current = 1, ub = st.size();

        while (current <= ub) {
            int idx=current;
            string str = st;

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
        
        total += current;
    }

    cout << "Total number of instructions: " << total << endl;

    return 0;
}