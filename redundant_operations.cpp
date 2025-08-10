#include <iostream>
#include <vector>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Simple matrix class
class Matrix {
    vector<vector<int>> data;
public:
    Matrix(int rows, int cols) {
        data.resize(rows, vector<int>(cols, 1));
    }

    // Simulating expensive transpose operation
    Matrix transpose() const {
        int rows = data.size();
        int cols = data[0].size();
        Matrix result(cols, rows);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result.data[j][i] = data[i][j];
        return result;
    }
    
    vector<int> multiply(const vector<int>& vec) const {
        int rows = data.size();
        int cols = data[0].size();
        vector<int> result(rows, 0);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result[i] += data[i][j] * vec[j];
        return result;
    }
};

// Redundant transpose inside loop 
vector<vector<int>> multiplyWithRedundantTranspose(const Matrix& mat, const vector<vector<int>>& vectors) {
    vector<vector<int>> results;
    for (const auto& vec : vectors) {
        Matrix transposed = mat.transpose();  // redundant every iteration
        results.push_back(transposed.multiply(vec));
    }
    return results;
}

// Optimized Transpose outside loop 
vector<vector<int>> multiplyWithOptimizedTranspose(const Matrix& mat, const vector<vector<int>>& vectors) {
    vector<vector<int>> results;
    Matrix transposed = mat.transpose();
    for (const auto& vec : vectors) {
        results.push_back(transposed.multiply(vec));
    }
    return results;
}

int main() {
    Matrix mat(500, 500);
    vector<vector<int>> vecs(10, vector<int>(500, 1));

    auto start = high_resolution_clock::now();
    auto resRedundant = multiplyWithRedundantTranspose(mat, vecs);
    auto end = high_resolution_clock::now();
    auto durationRedundant = duration_cast<milliseconds>(end - start).count();

    start = high_resolution_clock::now();
    auto resOptimized = multiplyWithOptimizedTranspose(mat, vecs);
    end = high_resolution_clock::now();
    auto durationOptimized = duration_cast<milliseconds>(end - start).count();

    cout << "Eliminating Redundant Operations\n";
    cout << "Redundant Transpose Time: " << durationRedundant << " ms\n";
    cout << "Optimized Transpose Time: " << durationOptimized << " ms\n";

    return 0;
}
