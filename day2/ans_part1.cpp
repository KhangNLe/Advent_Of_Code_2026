#include <iostream>
#include <fstream>
#include <string>

#define MODVAL 6

int getTitleVal(char c);
int calculateSteps(int b, int e);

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
