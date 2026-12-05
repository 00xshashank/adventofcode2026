#include <iostream>
#include <fstream>
#include <vector>
#include <set>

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

set<int> getValuesAfterSteps(int n, vector<Op> operations, set<int> sources) {
    if (n<=0) {
        return sources;
    }

    set<int> result=sources;
    for (int j: sources) {
        for (Op op: operations) {
            int i=j;

            switch (op.type) {
                case 'b': {
                    result.insert(i/10);
                } break;

                case 'o': {
                    cout << "Input to o: " << i;
                    int p=1, r=0;
                    while (i>0) {
                        r+=((i%8)*p);
                        p*=10;
                        i/=8;
                    }

                    cout << ", output: " << r << endl;
                    result.insert(r);
                } break;

                case '*': {
                    result.insert(i*op.val);
                } break;

                case '/': {
                    result.insert(i/op.val);
                } break;

                case 'n': {
                    result.insert(i*10 + op.val);
                } break;
                
                default: {
                    int r=0, p=1;
                    cout << "Input to switch: [ " << (op.type-'0') << " -> " << op.val << " ] : " << i;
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

                    cout << ", output: " << r << endl;
                    result.insert(r);
                }
            }
        }
    }

    cout << "Value of n: " << n << endl;
    cout << "Result values: " << endl;
    for (int x: result) {
        cout << x << endl;
    }

    return getValuesAfterSteps(n-1, operations, result);
}

void p1() {
    ifstream file("input.txt");
    string str;

    getline(file, str);

    vector<Op> operations = parse(str);

    cout << "Got operations: " << endl;
    for (Op op: operations) {
        cout << "type: " << op.type << ", value: " << op.val << endl;
    }

    set<int> values = getValuesAfterSteps(3, operations, {0});
    int sum=0;
    cout << "Values obtained: " << endl;
    for (int i: values) {
        cout << i << endl;
        sum+=i;
    }

    cout << "Sum: " << sum << endl;
}

int main() {
    p1();

    return 0;
}

