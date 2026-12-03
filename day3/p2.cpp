#include <iostream>
#include <math.h>
#include <fstream>
#include <vector>

using namespace std;

int main() {
    ifstream file("input-main.txt");
    vector<string> arr;
    string str;

    while (getline(file, str)) {
        arr.push_back(str);
    }

    int rows=arr.size(), cols=arr[0].size(), result=0;
    for (int i=0; i<rows-1; i++) {
        for (int j=0; j<cols-1; j++) {
            int belts = min(rows-1-i, cols-1-j);

            for (int k=1; k<=belts; k++) {
                for (int x=j; x<j+k; x++) {
                    if (arr[i][x]=='#') {
                        if (arr[i+x-j][j+k]=='#' && arr[i+k][j+k-(x-j)]=='#' && arr[i+k-(x-j)][j]=='#') {
                            result++;
                        }
                    }
                }
            }
        }
    }

    std::cout << result << endl;

    return 0;
}