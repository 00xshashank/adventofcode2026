#include <fstream>
#include <iostream>

using namespace std;

long long parseNumber(int& index, string s) {
    long long result = 0;
    int sign = 1;
    if (s[index]=='-') {
        sign = -1;
        index++;
    }

    while (index<s.size() && s[index]!=' ') {
        result = (result*10) + (s[index]-'0');
        index++;
    }

    return sign * result;
}

long long execute(string str, long long value) {
    int index = 0;
    index += string("acc = ").size();

    long long operand;
    if (str[index]=='a') {
        index += string("acc + ").size();
        operand = parseNumber(index, str);
        operand += value;
    } else {
        operand = parseNumber(index, str);
        index += string("- acc").size();
        operand -= value;
    }

    while (index<str.size() && str[index]!='i') index++;
    if (index<str.size()) {
        if (str[index]=='i') {
            index += string("if acc ").size();
        }

        bool conditionLess = false;
        if (str[index]=='<') {
            conditionLess = true;
        }
        index+=2;

        long long conditionValue = parseNumber(index, str);
        if ((conditionLess && value > conditionValue) || (!conditionLess && value < conditionValue)) {
            return value;
        }
    }

    return operand;
}

int main() {
    ifstream file("input-main.txt");
    string str;

    long long value = 2026;
    while (getline(file, str)) {
        value = execute(str, value);
    }

    cout << "Final value: " << value << endl;

    return 0;
}