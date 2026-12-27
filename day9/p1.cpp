#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>

using namespace std;

long long calculatePrintingCost(vector<string>& grid) {
    unordered_map<char,int> priceMap = unordered_map<char,int>({
        {'|', 2},
        {'-', 3},
        {'F', 5},
        {'7', 7},
        {'L', 11},
        {'J', 13},
        {'.', 0}
    });
    long long cost = 0;

    for (int i=0; i<grid.size(); i++) {
        for (int j=0; j<grid[0].size(); j++) {
            cost += priceMap[grid[i][j]] * (1 + i + (1000 * j));
        }
    }

    return cost;
}

void fillGrid(vector<string>& grid) {
    queue<pair<int,int>> q;
    int rows = grid.size(), cols = grid[0].size();
    
    for (int i=0; i<rows; i++) {
        for (int j=0; j<cols; j++) {
            if (grid[i][j]!='.') {
                if (i>0 && grid[i-1][j]=='.') {
                    q.push({i-1,j});
                }
                if (j>0 && grid[i][j-1]=='.') {
                    q.push({i,j-1});
                }
                if (i<rows-1 && grid[i+1][j]=='.') {
                    q.push({i+1,j});
                }
                if (j<cols-1 && grid[i][j+1]=='.') {
                    q.push({i,j+1});
                }
            }
        }
    }
    if (grid[0][0] == '.') {
        grid[0][0] = 'F';
        q.push({0,1});
        q.push({1,0});
    }
    if (grid[rows-1][0] == '.') {
        grid[rows-1][0] = 'L';
        q.push({rows-2,0});
        q.push({rows-1,1});
    }
    if (grid[0][cols-1] == '.') {
        grid[0][cols-1] = '7';
        q.push({0,cols-2});
        q.push({1,cols-1});
    }
    if (grid[rows-1][cols-1] == '.') {
        grid[rows-1][cols-1] = 'J';
        q.push({rows-2,cols-1});
        q.push({rows-1,cols-2});
    }

    while (!q.empty()) {
        pair<int,int> p=q.front();
        q.pop();

        // cout << "Popped: " << p.first << ", " << p.second << endl;
        if (grid[p.first][p.second]!='.') {
            continue;
        }

        bool filled = false;
        bool up = (p.first>0 && (grid[p.first-1][p.second] == 'F' || grid[p.first-1][p.second] == '|' || grid[p.first-1][p.second] == '7'));
        bool down = (p.first<rows-1 && (grid[p.first+1][p.second] == 'J' || grid[p.first+1][p.second] == '|' || grid[p.first+1][p.second] == 'L'));
        bool left = (p.second>0 && (grid[p.first][p.second-1] == 'F' || grid[p.first][p.second-1] == '-' || grid[p.first][p.second-1] == 'L'));
        bool right = (p.second<cols-1 && (grid[p.first][p.second+1] == 'J' || grid[p.first][p.second+1] == '-' || grid[p.first][p.second+1] == '7'));
        // cout << "Left: " << left << ", right: " << right << ", up: " << up << ", down: " << down << endl;

        if (left + right + up + down == 2) {
            if (left && right) {
                grid[p.first][p.second] = '-';
            } else if (left && up) {
                grid[p.first][p.second] = 'J';
            } else if (left && down) {
                grid[p.first][p.second] = '7';
            } else if (right && up) {
                grid[p.first][p.second] = 'L';
            } else if (right && down) {
                grid[p.first][p.second] = 'F';
            } else if (up && down) {
                grid[p.first][p.second] = '|';
            }

            filled = true;
        } else if (left + right + up + down < 2) {
            bool leftImpossible = (p.second<=0) 
            || (grid[p.first][p.second-1]=='7' || grid[p.first][p.second-1]=='|' || grid[p.first][p.second-1]=='J' || grid[p.first][p.second-1]=='#');
            bool rightImpossible = (p.second>=rows-1)
            || (grid[p.first][p.second+1]=='L' || grid[p.first][p.second+1]=='|' || grid[p.first][p.second+1]=='F' || grid[p.first][p.second+1]=='#');
            bool upImpossible = (p.first<=0)
            || (grid[p.first-1][p.second]=='L' || grid[p.first-1][p.second]=='-' || grid[p.first-1][p.second]=='J' || grid[p.first-1][p.second]=='#');
            bool downImpossible = (p.first>=cols-1)
            || (grid[p.first+1][p.second]=='F' || grid[p.first+1][p.second]=='-' || grid[p.first+1][p.second]=='7' || grid[p.first+1][p.second]=='#');

            // cout << "LeftImpossible: " << leftImpossible << ", rightImpossible: " << rightImpossible << ", upImpossible: " << upImpossible << ", downImpossible: " << downImpossible << endl;

            if ((left && right) || (upImpossible && downImpossible)) {
                grid[p.first][p.second] = '-';
            } else if ((left && up) || (rightImpossible && downImpossible)) {
                grid[p.first][p.second] = 'J';
            } else if ((left && down) || (rightImpossible && upImpossible)) {
                grid[p.first][p.second] = '7';
            } else if ((right && up) || (leftImpossible && downImpossible)) {
                grid[p.first][p.second] = 'L';
            } else if ((right && down) || (leftImpossible && upImpossible)) {
                grid[p.first][p.second] = 'F';
            } else if ((up && down) || (rightImpossible && leftImpossible)) {
                grid[p.first][p.second] = '|';
            }

            if (leftImpossible + rightImpossible + upImpossible + downImpossible == 2) {
                filled = true;
            }
        } else {
            // cout << "Warning: You have not thought of this" << endl;
        }

        if (filled) {
            if (p.first>0) {
                q.push({p.first-1, p.second});
            }
            if (p.first<rows-1) {
                q.push({p.first+1, p.second});
            }
            if (p.second>0) {
                q.push({p.first, p.second-1});
            }
            if (p.second<cols-1) {
                q.push({p.first, p.second+1});
            }
        }
    }
}

int main() {
    vector<string> grid;

    ifstream file("input.txt");
    string str;

    while (getline(file, str)) {
        grid.push_back(str);
    }

    fillGrid(grid);
    // cout << "Grid after filling:" << endl;
    // for (string s: grid) {
    //     cout << s << endl;
    // }

    cout << "Final printing cost: " << calculatePrintingCost(grid) << endl;
    return 0;
}