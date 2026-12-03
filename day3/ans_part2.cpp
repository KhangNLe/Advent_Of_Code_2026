#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <set>
#include <format>

void findAllPoints(std::set<std::array<int,2>> *points, std::string filePath);
int findSquares(std::set<std::array<int,2>> *points);

int main(){
    std::set<std::array<int,2>> points{};

    findAllPoints(&points, "test_data.txt");

    int squareCounts {findSquares(&points)};

    std::cout << std::format("Ans: {}", squareCounts) << std::endl;

}

void findAllPoints(std::set<std::array<int,2>> *points, std::string filePath){
    std::ifstream file(filePath);

    if (!file.is_open()){
        std::cerr << "Couldn't open the file" << std::endl;
        std::exit(EXIT_FAILURE);
    }

    int row {0};
    std::string line{};
    while(getline(file, line)){
        for (int i = 0; i < static_cast<int>(line.size()); i++){
            if (line[i] == '#'){
                points->insert(std::array<int,2>{i, row});
            }
        }
        row++;
    }
}

int findSquares(std::set<std::array<int,2>> *points){
    int sCount = 0;

    for (const auto& pA : *points){
        for (const auto& pB : *points){
            if (pA == pB) continue;

            const auto& [xA, yA] = pA;
            const auto& [xB, yB] = pB;

            int dx {xB - xA}, dy {yB - yA};
            int doubleMidX {xA + xB}, doubleMidY {yA + yB};


            int rotatedX = -dy;
            int rotatedY = dx;

            if ((doubleMidX - rotatedX) % 2 != 0 ||
                (doubleMidY - rotatedY) % 2 != 0 ) continue;

            std::array<int,2> pointC {
                ((doubleMidX - rotatedX) / 2),
                ((doubleMidY - rotatedY) / 2)
            };

            std::array<int,2> pointD {
                ((doubleMidX + rotatedX) / 2),
                ((doubleMidY + rotatedY) / 2)
            };

            if (points->contains(pointC) && points->contains(pointD)){
                sCount++;
            }
        }
    }

    return sCount / 4;
}
