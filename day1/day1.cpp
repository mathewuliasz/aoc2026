#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <array>

struct CompareMaxCounts {
    bool operator()(const std::array<int, 2>& a, const std::array<int, 2>& b) const {
        return a[1] < b[1];
    }
};

struct CompareMinCounts {
    bool operator()(const std::array<int, 2>& a, const std::array<int, 2>& b) const {
        return a[1] > b[1];
    }
};

using CustomMaxHeap = std::priority_queue<std::array<int, 2>, std::vector<std::array<int, 2>>, CompareMaxCounts>;
using CustomMinHeap = std::priority_queue<std::array<int, 2>, std::vector<std::array<int, 2>>, CompareMinCounts>;

template <typename Heap>
int mostCommonIds(Heap& heap, int k){
    int ans = 1;
    while (!heap.empty() && k > 0){
        auto top = heap.top();
        ans *= top[0];
        heap.pop();
        k--;
    }
    return ans;
}

int main(int argc, char* argv[]){
    if (argc < 2){
        return 1;
    }

    std::ifstream file(argv[1]);
    std::string line;
    std::unordered_map<int, int> counts;
    CustomMaxHeap maxHeap;
    CustomMinHeap minHeap;

    if (!file.is_open()){
        return 1;
    }

    while (std::getline(file, line)) {
        if (!line.empty()){
            counts[std::stoi(line)]++;
        }
    }

    for (const auto& [num, count] : counts){
        maxHeap.push({num, count});
        minHeap.push({num, count});
    }

    int maxThreeElements = mostCommonIds(maxHeap, 3);
    int minThreeElements = mostCommonIds(minHeap, 3);
    std::cout << "Top 3 Max Occuring Ids Multiplied:" << maxThreeElements << std::endl;
    std::cout << "Top 3 Min Occuring Ids Multiplied:" << minThreeElements << std::endl;
    return 0;
}
