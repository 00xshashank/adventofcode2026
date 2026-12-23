#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>

using namespace std;

enum InstructionType {
    POINT = 0,
    DISTANCE,
    BETWEEN
};

struct Instruction {
    string str;
    string point;
    InstructionType type;
    pair<int,int> location;
    vector<string> operands;
    bool done;
};

int parseNumber(string str, int& idx) {
    int multiplier = 1, n=0;
    if (str[idx]=='+') {
        idx++;
    }
    if (str[idx]=='-') {
        multiplier = -1;
        idx++;
    }

    while (idx<str.length() && str[idx]>='0' && str[idx]<='9') {
        n=(n*10)+(str[idx]-'0');
        idx++;
    }

    return n*multiplier;
}

pair<int,int> parseCoords(string str, int& idx) {
    int n1 = parseNumber(str, idx);
    idx++;
    int n2 = parseNumber(str, idx);

    return {n1, n2};
}

Instruction parseInstruction(string instr) {
    Instruction result;
    result.str = instr;

    int idx = 0;

    // Get the result point
    while (instr[idx] != ' ') {
        idx++;
    }
    result.point = instr.substr(0, idx);

    // Skip is
    idx+=4;

    switch (instr[idx]) {
        case 'b': {
            result.type = InstructionType::BETWEEN;
            idx+=string("between ").length();

            int start=idx;
            while (instr[idx]!=' ') {
                idx++;
            }
            result.operands.push_back(instr.substr(start, (idx-start)));


            idx++;
            while (instr[idx]!=' ') {
                idx++;
            }
            idx++;

            start=idx;
            while (idx<instr.length() && instr[idx]!=' ') {
                idx++;
            }
            result.operands.push_back(instr.substr(start, idx-start));
        } break;

        case 'a': {
            result.type = InstructionType::POINT;
            idx += 3;

            result.location = parseCoords(instr, idx);
        } break;

        default: {
            result.type = InstructionType::DISTANCE;
            
            result.location = parseCoords(instr, idx);

            idx += string(" from ").length();

            int start=idx;
            while (idx<instr.length() && instr[idx]!=' ') {
                idx++;
            }
            result.operands.push_back(instr.substr(start, idx-start));
        }
    }

    result.done = false;

    return result;
}

void executeInstruction(
    Instruction instruction,
    unordered_map<string, Instruction>& instructionMap,
    unordered_map<string, pair<int,int>>& pointCoords
);

void executeAtInstruction(
    Instruction instruction, 
    unordered_map<string, Instruction>& instructionMap,
    unordered_map<string, pair<int,int>>& pointCoords
) {
    // cout << "executeAtInstruction call for value: " << instruction.point << endl;
    pointCoords[instruction.point] = instruction.location;

    instruction.done = true;

    // cout << "Result for point: " << instruction.point << ": " << instruction.location.first << ", " << instruction.location.second << endl;
}

void executeBetweenInstruction(
    Instruction instruction, 
    unordered_map<string, Instruction>& instructionMap,
    unordered_map<string, pair<int,int>>& pointCoords
) {
    // cout << "executeBetweenInstruction call for value: " << instruction.point << endl;
    for (string op: instruction.operands) {
        if (!instructionMap[op].done) {
            executeInstruction(
                instructionMap[op],
                instructionMap,
                pointCoords
            );
        }
    }

    int x = (pointCoords[instruction.operands[0]].first + pointCoords[instruction.operands[1]].first) / 2;
    int y = (pointCoords[instruction.operands[0]].second + pointCoords[instruction.operands[1]].second) / 2;

    pointCoords[instruction.point] = {x, y};
    instruction.done = true;

    // cout << "Result for point: " << instruction.point << ": " << x << ", " << y << endl;
}

void executeDistanceInstruction(
    Instruction instruction, 
    unordered_map<string, Instruction>& instructionMap,
    unordered_map<string, pair<int,int>>& pointCoords
) {
    // cout << "executeDistanceInstruction call for value: " << instruction.point << endl;

    for (string op: instruction.operands) {
        if (!instructionMap[op].done) {
            executeInstruction(
                instructionMap[op],
                instructionMap,
                pointCoords
            );
        }
    }

    int x = instruction.location.first + pointCoords[instruction.operands[0]].first;
    int y = instruction.location.second + pointCoords[instruction.operands[0]].second;

    pointCoords[instruction.point] = {x, y};
    instruction.done = true;

    // cout << "Result for point: " << instruction.point << ": " << x << ", " << y << endl;
}

void executeInstruction(
    Instruction instruction,
    unordered_map<string, Instruction>& instructionMap,
    unordered_map<string, pair<int,int>>& pointCoords
) {
    switch(instruction.type) {
        case InstructionType::BETWEEN: {
            executeBetweenInstruction(
                instruction,
                instructionMap,
                pointCoords
            );
        } break;

        case InstructionType::DISTANCE: {
            executeDistanceInstruction(
                instruction,
                instructionMap,
                pointCoords
            );
        } break;

        case InstructionType::POINT: {
            executeAtInstruction(
                instruction,
                instructionMap,
                pointCoords
            );
        }
    }
}

int main() {
    ifstream file("input.txt");
    string str;

    vector<string> instructionStrings;
    while (getline(file, str)) {
        instructionStrings.push_back(str);
    }

    unordered_map<string, Instruction> instructionMap;
    unordered_map<string, pair<int,int>> pointCoords;
    for (string s: instructionStrings) {
        Instruction instruction = parseInstruction(s);
        instructionMap[instruction.point] = instruction;
    }

    executeInstruction(
        instructionMap["SHOVEL"],
        instructionMap,
        pointCoords
    );

    cout << "Final coordinates of SHOVEL: " << pointCoords["SHOVEL"].first << ", " << pointCoords["SHOVEL"].second << endl;

    return 0;
}