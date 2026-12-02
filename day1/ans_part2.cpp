#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main(){
    ifstream file("data.txt");

    if (!file.is_open()){
        cerr<< "Couldn't open file" << endl;
        return 1;
    }

    vector<int> nums {};
    unordered_map<int, int> count {};
    string line;
    int val;

    while (getline(file, line)){
        try {
            val = stoi(line);
            nums.push_back(val);
        } catch (const exception& e){
            continue;
        }
    }

    vector<int> freq[nums.size() + 1];

    for (int n : nums){
        count[n] = 1 + count[n];
    }

    for (const auto& e : count){
        freq[e.second].push_back(e.first);
    }

    int ans {1}, k {3};

    for (int i = 0; i < nums.size(); i++){
        for (int n : freq[i]){
            if (k == 0){
                cout << "Answer: " << ans << endl;
                return 0;
            }
            ans *= n;
            k--;
        }
    }
    return 0;
}
