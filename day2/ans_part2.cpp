#include <iostream>
#include <fstream>
#include <memory>
#include <string>
#include <unordered_map>


#define MODVAL 6

int getTitleVal(char c);
int calculateSteps(int b, int e);
std::unordered_map<char, int> getCharFreq(std::string line, int size);
std::string rebuildInstruction(std::string line, int size);

int main(){
    std::ifstream file("data.txt");

    if (!file.is_open()){
        std::cerr<< "Couldn't open file" << std::endl;
        return 1;
    }

    std::string line {};

    getline(file,line);

    if (line.size() == 0){
        std::cerr<<"First line of file is empty" << std::endl;
    }

    int currPos {1}, totStep {0}, targetPos{};
    int len = static_cast<int>(line.size());
    line = rebuildInstruction(line, len);

    for (int i = 0; i < len; i++){
        targetPos = getTitleVal(line[i]);
        if (targetPos == 0) {
            std::cout << "Unknown title :" << line[i] << std:: endl;
        }
        totStep += calculateSteps(currPos, targetPos);
        currPos = targetPos;
    }

    std::cout << "Answer: " << totStep << std::endl;


    return 0;
}

int getTitleVal(char c){
    switch (c){
        case 'r':
            return 1;
        case 'o':
            return 2;
        case 'y':
            return 3;
        case 'g':
            return 4;
        case 'b':
            return 5;
        case 'v':
            return 6;
    }
    return 0;
}

int calculateSteps(int b, int e){
    int smallestStep = e;
    int biggestStep = e + MODVAL;

    if (smallestStep - b <= 0){
        return biggestStep - b;
    } else {
        return smallestStep - b;
    }
}

std::unordered_map<char, int> getCharFreq(std::string line, int size){
    std::unordered_map<char, int> freq {};
    for (int i = 0; i < size; i++){
        freq[line[i]]++;
    }
    return freq;
}

std::string rebuildInstruction(std::string line, int size){
    std::unordered_map<char, int> freq = getCharFreq(line, size);
    std::string ans{""}, layout{"rvbgyo"};
    int amount {0};
    for (int i = 0; i < static_cast<int>(layout.size()); i++){
        amount = freq[layout[i]];
        while (amount > 0){
            ans.push_back(layout[i]);
            amount--;
        }
    }
    return ans;
}
