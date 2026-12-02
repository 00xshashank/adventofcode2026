#include <iostream>
#include <fstream>
#include <unordered_map>

using namespace std;

int main() {
    string order = "oygbvr";

    ifstream file("input-main.txt");
    string path;

    getline(file, path);

    int d=0;
    unordered_map<char,int> m;
    for (char c: path) {
        m[c]+=1;
    }

    cout << "Counts map:" << endl;
    for (pair<char,int> p:m) {
        cout << p.first << '\t' << p.second << endl;
    }

    int skips=0;
    for (int i=order.length()-1; i>=0; i--) {
        while (i>=0 && m[order[i]]==0) {
            i--;
            skips++;
        }
        
        if (i>=0 && m[order[i]]>=0) {
            d+=6-skips+((m[order[i]]-1)*6);
            m[order[i]]=0;
        }

        skips=1;
    }

    cout << d << endl;

    return 0;
}