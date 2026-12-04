#include <cstdlib>
#include <iostream>
#include <fstream>
#include <ostream>
#include <string>
#include <vector>
#include <utility>

void getInstructions(std::vector<std::string> &strs, std::string filePath);
int getMinimumRepeatingSubstr(const std::string line);


int main(){
    std::vector<std::string> lines {};
    std::vector<std::pair<std::string, int>> tests {
        {"rgbrgbrgbrg", 3},
        {"?rv", 2},
        {"o??v???y", 5},
        {"??bg?v??", 4},
        {"??b?????", 1},
        {"??????", 1}
    };

    for (const auto& p : tests){
        int result {getMinimumRepeatingSubstr(p.first)};
        if (p.second != result){
            std::cout << "Mismatching result for: " << p.first << std::endl;
            std::cout << "Expect: " << p.second
                << " Got: " << result <<std::endl;
            return 1;
        }
    }

    getInstructions(lines, "data.txt");

    long ans{0};

    for (const auto& line : lines){
        ans += getMinimumRepeatingSubstr(line);
    }

    std::cout << "Answer: " << ans << std::endl;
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

int getMinimumRepeatingSubstr(const std::string line){
    int len {static_cast<int>(line.size())};

    for (int k = 1; k <= len; k++){
        std::string str(k, '?');

        bool isValid = true;

        for (int i = 0; i < len; i++){
            int strIdx {i % k};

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
