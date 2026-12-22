#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <queue>

using namespace std;

int main() {
    ifstream file("input.txt");
    string str;

    unordered_map<int,int> vertexCount;
    unordered_map<int,vector<int>> vertexMap;

    while (getline(file, str)) {
        int source=0, n=0, idx=0;
        while (str[idx]!='-') {
            source=(source*10)+(str[idx]-'0');
            idx++;
        }
        idx++;

        while (idx<str.length()) {
            n=0;
            while (idx<str.length() && str[idx]!=',') {
                n=n*10+(str[idx]-'0');
                idx++;
            }

            vertexMap[n].push_back(source);
            vertexMap[source].push_back(n);
            vertexCount[n]++;
            vertexCount[source]++;

            idx++;
        }
    }

    cout << "Number of elements: " << vertexCount.size() << endl;
    queue<int> q;
    for (pair<int,int> p: vertexCount) {
        if (p.second<=2) {
            q.push(p.first);
        }
    }
    int vertex;
    while (!q.empty()) {
        vertex = q.front();
        q.pop();

        for (int connected: vertexMap[vertex]) {
            vertexCount[connected]--;
            vertexCount[vertex]--;
            if (vertexCount[connected]>0) {
                q.push(connected);
            }
        }
    }

    cout << "Last vertex popped: " << vertex << endl;

    return 0;
}
