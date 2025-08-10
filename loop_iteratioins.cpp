#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Full traversal
int findFirstGreater(const vector<int>& sortedVec, int target) {
    for (size_t i = 0; i < sortedVec.size(); ++i) {
        if (sortedVec[i] > target)
            return sortedVec[i];
    }
    return -1; 
}

 // Early exit traversal. The loop breaks once condition is met
int findFirstGreaterOptimized(const vector<int>& sortedVec, int target) {
    for (size_t i = 0; i < sortedVec.size(); ++i) {
        if (sortedVec[i] > target)
            return sortedVec[i]; // early exit
    }
    return -1;
}

int main() {
    vector<int> sortedData(1000000000);
    for (int i = 0; i < 1000000000; ++i) sortedData[i] = i;

    int target =  131114;

    // Measures full traversal
    auto start = high_resolution_clock::now();
    int res1 = findFirstGreater(sortedData, target);
    auto end = high_resolution_clock::now();
    auto durationNaive = duration_cast<microseconds>(end - start).count();

    // Measure early exit traversal
    start = high_resolution_clock::now();
    int res2 = findFirstGreaterOptimized(sortedData, target);
    end = high_resolution_clock::now();
    auto durationOptimized = duration_cast<microseconds>(end - start).count();

    cout << "Reduce Loop Iteration\n";
    cout << "Initial Result: " << res1 << ", Time: " << durationNaive << " us\n";
    cout << "Optimized Result: " << res2 << ", Time: " << durationOptimized << " us\n";

    return 0;
}
