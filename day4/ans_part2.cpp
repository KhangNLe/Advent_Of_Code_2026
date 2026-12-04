#include <cstdarg>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <ostream>
#include <string>
#include <vector>
#include <utility>

void getInstructions(std::vector<std::string> &strs, std::string filePath);
long getMinimumRepeatingSubstr(const std::string line);
void mergeString(std::vector<std::string> &strs, std::string *line);


int main(){
    std::vector<std::string> lines {};
    std::pair<std::string, int> test {
        "rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r",
        16
    };

    if (test.second != getMinimumRepeatingSubstr(test.first)){
        std::cout << "Mismatch answer on test" << std::endl;
        std::cout << "Expect: " << test.second
            << " Got: " << getMinimumRepeatingSubstr(test.first)
            << std::endl;
        return 1;
    }

    getInstructions(lines, "data.txt");

    std::string instruction {};
    mergeString(lines, &instruction);

    std::cout << "Answer: " << getMinimumRepeatingSubstr(instruction)
        << std::endl;
    return 0;
}

void getInstructions(std::vector<std::string> &strs, std::string filePath){
    std::ifstream file(filePath);
    if (!file.is_open()){
        std::cerr << "Couldn't open file" << std::endl;
        std::exit(EXIT_FAILURE);
    }
    std::string line{};

    while(std::getline(file, line)){
        strs.push_back(line);
    }
}

long getMinimumRepeatingSubstr(const std::string line){
    int len {static_cast<int>(line.size())};

    for (long k = 1; k <= len; k++){
        std::string str(k, '?');

        bool isValid = true;

        for (long i = 0; i < len; i++){
            int a = static_cast<int>(k);
            int b = static_cast<int>(i);
            int strIdx {b % a};

            if (line[i] != '?'){
                if (str[strIdx] == '?'){
                    str[strIdx] = line[i];
                } else if (str[strIdx] != line[i]){
                    isValid = false;
                    break;
                }
            }
        }

        if (isValid){
            return k;
        }
    }
    return 0;
}

void mergeString(std::vector<std::string> &strs, std::string *line){
    for (const auto& str : strs){
        line->append(str);
    }
}
