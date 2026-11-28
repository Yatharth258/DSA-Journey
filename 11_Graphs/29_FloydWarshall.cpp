
#include <bits/stdc++.h>
using namespace std;

// Problem: Floyd-Warshall Algorithm - All Pairs Shortest Path

class Solution {
public:
    void shortest_distance(vector<vector<int>>& matrix) {

        int n = matrix.size();

        // Convert -1 (no direct edge) into infinity
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                if (matrix[i][j] == -1) {
                    matrix[i][j] = 1e9;
                }

                // Distance from a vertex to itself is 0
                if (i == j) {
                    matrix[i][j] = 0;
                }
            }
        }

        // Floyd-Warshall
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {

                    if (matrix[i][k] != 1e9 &&
                        matrix[k][j] != 1e9) {

                        matrix[i][j] = min(
                            matrix[i][j],
                            matrix[i][k] + matrix[k][j]
                        );
                    }
                }
            }
        }

        // Convert infinity back to -1
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                if (matrix[i][j] == 1e9) {
                    matrix[i][j] = -1;
                }
            }
        }
    }
};

int main() {

    vector<vector<int>> matrix = {
        {0, 5, -1, 10},
        {-1, 0, 3, -1},
        {-1, -1, 0, 1},
        {-1, -1, -1, 0}
    };

    Solution obj;
    obj.shortest_distance(matrix);

    for (auto row : matrix) {
        for (int x : row) {
            cout << x << " ";
        }
        cout << endl;
    }

    return 0;
}

// Time Complexity: O(V^3)
// Three nested loops iterate over all possible intermediate,
// source, and destination vertices.

// Space Complexity: O(1) auxiliary space
// The algorithm modifies the given matrix directly and uses
// only a few extra variables.
