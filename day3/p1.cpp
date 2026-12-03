#include <iostream>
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
            if (arr[i][j]=='#') {
                for (int k=j+1; k<cols; k++) {
                    if (arr[i][k]=='#') {
                        if (i+k-j<rows && arr[i+k-j][j]=='#' && arr[i+k-j][k]=='#') {
                            result++;
                        }
                    }
                }
            }
        }
    }

    cout << result << endl;

    return 0;
}