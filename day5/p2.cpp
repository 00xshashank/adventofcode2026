#include <iostream>
#include <fstream>
#include <vector>
#include <queue>

using namespace std;

typedef struct Op {
    char type;
    int val;
} Op;

vector<Op> parse(string st) {
    vector<Op> result;
    int idx = 0;

    while (idx<st.size()) {
        while (idx<st.size() && st[idx]!='[') {
            idx++;
        }

        idx++;
        if (idx>=st.size()) break;

        switch (st[idx])
        {
            case 'b': {
                result.push_back(Op{ type: 'b', val: -1 });
                idx+=4;
            }
            break;

            case 'o': {
                idx+=3;
                result.push_back(Op{ type: 'o', val: -1 });
            } break;

            case '*': {
                idx++;
                result.push_back(Op{ type: '*', val: (st[idx]-'0') });
                idx++;
            } break;

            case '/': {
                idx++;
                result.push_back(Op{ type: '/', val: (st[idx]-'0') });
                idx++;
            } break;
            
            default: {
                int digit1=st[idx]-'0';
                idx++;
                if (st[idx]=='-') {
                    idx+=2;
                    int digit2=st[idx]-'0';
                    result.push_back(Op{ type: char('0'+digit1), val: digit2 });
                } else {
                    result.push_back(Op{ type: 'n', val: digit1 });
                }
            }
        }

        idx++;
    }

    return result;
}

int getSumOfAllValues(vector<Op> operations) {
    vector<bool> present(10000, false);
    queue<int> q;
    q.push(0);

    while (!q.empty()) {
        int j=q.front(), res;
        q.pop();

        for (Op op: operations) {
            int i=j;

            switch (op.type) {
                case 'b': {
                    res = i/10;
                } break;

                case 'o': {
                    int p=1, r=0;
                    while (i>0) {
                        r+=((i%8)*p);
                        p*=10;
                        i/=8;
                    }
                    res = r;
                } break;

                case '*': {
                    res = i*op.val;
                } break;

                case '/': {
                    res = i/op.val;
                } break;

                case 'n': {
                    res = i*10 + op.val;
                } break;
                
                default: {
                    int r=0, p=1;
                    if (i==0 && (op.type-'0')==0) {
                        r=op.val;
                    } else {
                        while (i>0) {
                            if (i%10 == (op.type-'0')) {
                                r+=(op.val*p);
                            } else {
                                r+=((i%10)*p);
                            }

                            i/=10;
                            p*=10;
                        }
                    }

                    res = r;
                }
            }

            if (res<10000) {
                if (!present[res]) q.push(res);
                present[res] = true;
            }
        }
    }

    int sum=0;
    for (int i=0; i<10000; i++) {
        if (present[i]) {
            sum+=i;
        }
    }

    return sum;
}

int main() {
    ifstream file("input.txt");
    string str;

    getline(file, str);

    vector<Op> operations = parse(str);
    cout << "Sum: " << getSumOfAllValues(operations) << endl;

    return 0;
}

