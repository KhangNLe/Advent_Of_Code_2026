#include <iostream>
#include <fstream>
#include <format>
#include <map>
#include <vector>
#include <array>
#include <string>


#define CAL_SIZE(x,y)((y) - (x))

int s_counter = 0;

void findSquare(std::vector<int> *rows, std::array<int,2> pos, int currRow);
void findSquareFromLinePosition(
        std::map<std::array<int,2>, std::vector<int>> *positions,
        std::string line,
        int lineNum);


int main(){
    std::ifstream file("data.txt");

    if (!file.is_open()){
        std::cerr << "Couldn't open file" << std::endl;
        return 1;
    }

    int row {0};
    std::string line{};
    std::map<std::array<int,2>, std::vector<int>> positions {};

    while(std::getline(file, line)){
        findSquareFromLinePosition(&positions, line, row);
        row++;
    }

    std::cout << std::format("Ans: {}", s_counter) << std::endl;
}

void findSquareFromLinePosition(
        std::map<std::array<int,2>, std::vector<int>> *positions,
        std::string line,
        int lineNum){
    std::vector<int> seenPos {};

    for (int i = 0; i < static_cast<int>(line.size()); i++){
        if (line[i] == '#'){
            for (const auto& n : seenPos){
                std::array<int, 2> pos {n, i};
                auto it = positions->find(pos);

                if (it != positions->end()){
                    findSquare(&(it->second), pos, lineNum);
                }

                (*positions)[pos].push_back(lineNum);
            }
           seenPos.push_back(i);
        }
    }
}

void findSquare(std::vector<int> *rows, std::array<int,2> pos, int currRow){
    int edge = CAL_SIZE(pos[0], pos[1]);
    for (const auto& row : (*rows)){
        if ((currRow - row) == edge){
            s_counter++;
        }
    }
}

