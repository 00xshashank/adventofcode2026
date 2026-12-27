#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <climits>

using namespace std;

vector<pair<int,int>> directions = {{1,0},{-1,0},{0,1},{0,-1}};

int minCostNotDone(vector<vector<int>>& costs, vector<bool>& done, int row) {
    if (row == costs.size()) {
        return 0;
    }

    int minValue = INT_MAX;
    for (int i=0; i<costs[0].size(); i++) {
        if (!done[i] && costs[row][i]!=-1) {
            done[i] = true;
            int val = minCostNotDone(costs, done, row+1);
            if (val != -1) {
                minValue = min(minValue, costs[row][i] + val);
            }
        }
    }

    if (minValue == INT_MAX) return -1;

    return minValue;
}

int findMinCost(vector<vector<int>>& costs) {
    vector<bool> done = vector<bool>(costs[0].size());

    return minCostNotDone(costs, done, 0);
}

int main() {
    ifstream file("input.txt");
    string str;

    long long product = 1;

    while (true) {
        vector<string> grid;

        while (getline(file, str)) {
            if (str == "") {
                break;
            }
            grid.push_back(str);
        }

        if (grid.size() == 0) {
            break;
        }

        int rows = grid.size(), cols = grid[0].size(), robotCount = 0, shelterCount = 0;
        vector<pair<int,int>> robots = {};
        vector<pair<int,int>> shelters = {};

        for (int i=0; i<rows; i++) {
            for (int j=0; j<cols; j++) {
                if (grid[i][j] == '@') {
                    robots.push_back({i,j});
                    grid[i][j] = '0'+robotCount;
                    robotCount++;
                } else if (grid[i][j] == 'S') {
                    shelters.push_back({i,j});
                    grid[i][j] = 'a'+shelterCount;
                    shelterCount++;
                }
            }
        }
        
        vector<vector<int>> costs = vector<vector<int>>(robotCount, vector<int>(shelterCount, -1));
        for (pair<int,int> robot: robots) {
            queue<tuple<int,int,int>> q;
            q.push({robot.first, robot.second, 0});
            char robotIdx = grid[robot.first][robot.second];

            while (!q.empty()) {
                tuple<int,int,int> p = q.front();
                q.pop();

                if (grid[get<0>(p)][get<1>(p)]>='a') {
                    if (costs[robotIdx-'0'][grid[get<0>(p)][get<1>(p)] - 'a'] == -1) {
                        costs[robotIdx-'0'][grid[get<0>(p)][get<1>(p)] - 'a'] = get<2>(p);
                    } else {
                        costs[robotIdx-'0'][grid[get<0>(p)][get<1>(p)] - 'a'] = min(costs[robotIdx-'0'][grid[get<0>(p)][get<1>(p)] - 'a'], get<2>(p));
                    }
                }

                for (pair<int,int> dir: directions) {
                    int r = get<0>(p)+dir.first;
                    int c = get<1>(p)+dir.second;

                    if (r>=0 && r<rows && c>=0 && c<cols && grid[r][c]!='#' && grid[r][c]!=robotIdx) {
                        if (grid[r][c]<'a') {
                            grid[r][c]=robotIdx;
                        }
                        q.push({r,c,get<2>(p)+1});
                    }
                }
            }
        }

        int minCost = findMinCost(costs);
        product *= minCost;
    }

    cout << "Final product: " << product << endl;

    return 0;
}