#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <cmath>

using namespace std;

void eraseElement(vector<int>& v, int element) {
    for (int i=0; i<v.size(); i++) {
        if (v[i]==element) {
            v.erase(v.begin() + i);
            break;
        }
    }
}

int main() {
    ifstream file("input-main.txt");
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

    int source = -1, side = sqrt(vertexCount.size());
    for (pair<int,int> p: vertexCount) {
        if (p.second==2) {
            source = p.first;
        }
    }

    cout << "Number of elements: " << vertexCount.size() << endl;
    cout << "Side of the square: " << side << endl;

    vector<vector<int>> grid(side, vector<int>(side));
    grid[0][0] = source;
    grid[0][1] = vertexMap[source][0];
    grid[1][0] = vertexMap[source][1];

    vertexCount[source]-=2;
    vertexCount[grid[1][0]]-=1;
    vertexCount[grid[0][1]]-=1;

    eraseElement(vertexMap[source], grid[0][1]);
    eraseElement(vertexMap[source], grid[1][0]);
    eraseElement(vertexMap[grid[0][1]], source);
    eraseElement(vertexMap[grid[1][0]], source);

    for (int m = 2; m < (2*side-1); m++) {
        for (int n = 1; n < m; n++) {
            int x = m-n, y = n;
            if (x>=side || y>=side) continue;

            for (int i=0; i<vertexMap[grid[x-1][y]].size(); i++) {
                int vertex1 = vertexMap[grid[x-1][y]][i];
                for (int j=0; j<vertexMap[grid[x][y-1]].size(); j++) {
                    int vertex2 = vertexMap[grid[x][y-1]][j];

                    if (vertex1 == vertex2) {
                        grid[x][y] = vertex1;

                        int sourceUp = grid[x][y-1];
                        int sourceRight = grid[x-1][y];

                        vertexMap[sourceRight].erase(vertexMap[sourceRight].begin() + i);
                        vertexMap[sourceUp].erase(vertexMap[sourceUp].begin() + j);

                        eraseElement(vertexMap[vertex1], sourceUp);
                        eraseElement(vertexMap[vertex1], sourceRight);

                        vertexCount[vertex1]-=2;
                        vertexCount[grid[x][y-1]]-=1;
                        vertexCount[grid[x-1][y]]-=1;
                    }
                }
            }
        }

        if (m<side) {
            grid[m][0] = vertexMap[grid[m-1][0]][0];
            eraseElement(vertexMap[grid[m][0]], grid[m-1][0]);
            eraseElement(vertexMap[grid[m-1][0]], grid[m][0]);
            vertexCount[grid[m][0]]-=1;
            vertexCount[grid[m-1][0]]-=1;

            grid[0][m] = vertexMap[grid[0][m-1]][0];
            eraseElement(vertexMap[grid[0][m]], grid[0][m-1]);
            eraseElement(vertexMap[grid[0][m-1]], grid[0][m]);
            vertexCount[grid[0][m]]-=1;
            vertexCount[grid[0][m-1]]-=1;
        }
    }

    pair<int,int> realCoords1 = {30,47};
    pair<int,int> realCoords2 = {59,29};

    pair<int,int> coords1, coords2, pointCoords;
    int remaining = 3, target = 2026;
    for (int i=side-1; i>=0; i--) {
        if (remaining <= 0) break;
        for (int j=side-1; j>=0; j--) {
            if (remaining <= 0) break;
            if (grid[i][j] == 1) {
                coords1 = {side-1-i,j};
                remaining--;
            }
            if (grid[i][j] == 2) {
                coords2 = {side-1-i,j};
                remaining--;
            }
            if (grid[i][j] == target) {
                pointCoords = {side-1-i,j};
                remaining--;
            }
        }
    }

    if ((realCoords1.first - realCoords2.first)*(coords1.first - coords2.first) < 0) {
        coords1.first = side-1-coords1.first;
        coords2.first = side-1-coords2.first;
        pointCoords.first = side-1-pointCoords.first;
    }
    if ((realCoords1.second - realCoords2.second)*(coords1.second - coords2.second) < 0) {
        coords1.second = side-1-coords1.second;
        coords2.second = side-1-coords2.second;
        pointCoords.second = side-1-pointCoords.second;
    }

    int xoffset = (realCoords1.first - coords1.first);
    int yoffset = (realCoords1.second - coords1.second);

    cout << "Final coordinates: " << (pointCoords.second+yoffset) << ", " << (pointCoords.first+xoffset) << endl;

    return 0;
}
