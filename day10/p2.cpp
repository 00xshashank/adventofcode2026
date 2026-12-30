#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <set>

using namespace std;

struct Compare {
    bool operator()(tuple<vector<pair<int,int>>, int, int> a, tuple<vector<pair<int,int>>, int, int> b) {
        return get<1>(a) > get<1>(b);
    }
};

vector<vector<pair<int,int>>> getNextPoints(
    vector<pair<int,int>> currentPoints, 
    vector<string>& grid
) {
    vector<vector<pair<int,int>>> nextPoints;
    vector<pair<int,int>> directions = {{1,0}, {-1,0}, {0,1}, {0,-1}};

    int rows = grid.size(), cols = grid[0].size();
    for (int d=0; d<directions.size(); d++) {
        pair<int,int> direction = directions[d];
        vector<pair<int,int>> movedPoints;

        for (pair<int,int> point: currentPoints) {
            movedPoints.push_back({point.first+direction.first, point.second+direction.second});
        }

        int modified = movedPoints.size();
        for (int i=0; i<movedPoints.size(); i++) {
            if (
                movedPoints[i].first<0 || movedPoints[i].first>=rows 
                || movedPoints[i].second<0 || movedPoints[i].second>=cols 
                || grid[movedPoints[i].first][movedPoints[i].second]=='#'
            ) {
                modified--;
                movedPoints[i] = currentPoints[i];
            }
        }

        if (modified==0) {
            continue;
        }

        nextPoints.push_back({movedPoints});
    }

    return nextPoints;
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
                    robotCount++;
                } else if (grid[i][j] == 'S') {
                    shelters.push_back({i,j});
                    shelterCount++;
                }
            }
        }

        queue<vector<pair<int,int>>> q;
        set<vector<pair<int,int>>> visited;
        q.push(robots);

        int cost = 0, qs = 1, i;
        while (true) {
            qs = q.size();
            for (i=0; i<qs; i++) {
                vector<pair<int,int>> robotPositions = q.front();
                q.pop();

                int count = 0;
                for (pair<int,int> position: robotPositions) {
                    if (grid[position.first][position.second]=='S') {
                        count++;
                    }
                }
                if (count==robotPositions.size()) {
                    cout << "Number of steps for this grid: " << cost << endl;
                    product *= cost;
                    cout << "Terminal state reached" << endl;
                    break;
                }

                vector<vector<pair<int,int>>> nextPoints = getNextPoints(robotPositions, grid);
                for (auto next: nextPoints) {
                    if (!visited.insert(next).second) {
                        continue;
                    }

                    q.push(next);
                }
            }

            if (i!=qs) {
                break;
            }

            cost++;
            cout << "Incremented cost to: " << cost << ", queue size is now: " << q.size() << endl;
        }
    }

    cout << "Final product: " << product << endl;

    return 0;
}
