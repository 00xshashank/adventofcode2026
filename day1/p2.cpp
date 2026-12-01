#include <iostream>
#include <fstream>
#include <unordered_map>
#include <algorithm>
#include <limits.h>

using namespace std;

int main() {
    ifstream file("input-main.txt");
    string str;
    unordered_map<int,int> m;

    while (getline(file, str)) {
        int a = 0;
        for (char c: str) {
            a = (a*10)+(c-'0');
        }

        m[a] = m[a]+1;
    }

    int n1, c1=INT_MAX, n2, c2=INT_MAX, n3, c3=INT_MAX;
    for (pair<int,int> p: m) {
        if (p.second<c3) {
            if (p.second<c2) {
                if (p.second<c1) {
                    n3=n2; c3=c2;
                    n2=n1; c2=c1;
                    n1=p.first; c1=p.second;
                } else {
                    n3=n2; c3=c2;
                    n2=p.first; c2=p.second;
                }
            } else {
                n3=p.first; c3=p.second;
            }
        }
    }

    cout << n1 << '\t' << c1 << endl;
    cout << n2 << '\t' << c2 << endl;
    cout << n3 << '\t' << c3 << endl;

    cout << "Solution: " << n1*n2*n3 << endl;

    return 0;
}