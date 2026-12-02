#include <iostream>
#include <fstream>
#include <unordered_map>

using namespace std;

int main() {
    unordered_map<char,int> m = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5},
    };

    ifstream file("input-main.txt");
    string path;

    getline(file, path);

    int d=0;
    char p='r';
    for (char c: path) {
        if (m[c]>m[p]) {
            d+=m[c]-m[p];
        } else {
            d+=6-(m[p]-m[c]);
        }

        p=c;
    }

    cout << d << endl;

    return 0;
}