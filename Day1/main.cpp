#include <iostream>
#include <fstream>
#include <vector>
#include <map>

int main() {
    std::vector<int> nums;
    std::map<int, int> numsMap;
    int first = -1;
    int second = -1;
    int third = -1;

    std::ifstream input("numbers.txt");
    if (!input.is_open()) {return 1;}

    int num;
    while (input >> num) {
        nums.push_back(num);
    }
    input.close();

    for (int num : nums) {
        if (!numsMap.count(num)) {
            numsMap[num] = 1;
        }
        else {
            numsMap[num]++;
        }
    }
    for (auto& entry : numsMap) {
        if (first == -1 || entry.second < numsMap[first]) {
            third = second;
            second = first;
            first = entry.first;
        }
        else if (second == -1 || entry.second < numsMap[second]) {
            third = second;
            second = entry.first;
        }
        else if (third == -1 || entry.second < numsMap[third]) {
            third = entry.first;
        }
    }
    long long total = (long long)first*second*third;

    std::cout << first << " " << second << " " << third << std::endl;
    std::cout << total << std::endl;
    return 0;
}