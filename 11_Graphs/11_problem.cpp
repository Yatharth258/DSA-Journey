//Surrounded Regions – Replace all 'O' (or '0') that are not connected to the boundary with 'X', using DFS.


#include <bits/stdc++.h>
using namespace std;

class Solution {
private:

    void dfs(int row, int col, vector<vector<int>>& vis,
             vector<vector<char>>& mat, int delrow[], int delcol[]) {

        vis[row][col] = 1;

        int n = mat.size();
        int m = mat[0].size();

        // Check top, right, bottom, left
        for(int i = 0; i < 4; i++) {

            int nrow = row + delrow[i];
            int ncol = col + delcol[i];

            if(nrow >= 0 && nrow < n &&
               ncol >= 0 && ncol < m &&
               !vis[nrow][ncol] && mat[nrow][ncol] == 'O') {

                dfs(nrow, ncol, vis, mat, delrow, delcol);
            }
        }
    }

public:

    // Function to replace surrounded O's with X's
    vector<vector<char>> fill(int n, int m, vector<vector<char>> mat) {

        int delrow[] = {-1, 0, +1, 0};
        int delcol[] = {0, +1, 0, -1};

        vector<vector<int>> vis(n, vector<int>(m, 0));

        // Traverse first row and last row
        for(int j = 0; j < m; j++) {

            // First row
            if(!vis[0][j] && mat[0][j] == 'O') {
                dfs(0, j, vis, mat, delrow, delcol);
            }

            // Last row
            if(!vis[n-1][j] && mat[n-1][j] == 'O') {
                dfs(n-1, j, vis, mat, delrow, delcol);
            }
        }

        // Traverse first column and last column
        for(int i = 0; i < n; i++) {

            // First column
            if(!vis[i][0] && mat[i][0] == 'O') {
                dfs(i, 0, vis, mat, delrow, delcol);
            }

            // Last column
            if(!vis[i][m-1] && mat[i][m-1] == 'O') {
                dfs(i, m-1, vis, mat, delrow, delcol);
            }
        }

        // Replace all unvisited O's with X's
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                if(!vis[i][j] && mat[i][j] == 'O') {
                    mat[i][j] = 'X';
                }
            }
        }

        return mat;
    }
};

int main() {

    vector<vector<char>> mat = {
        {'X', 'X', 'X', 'X'},
        {'X', 'O', 'O', 'X'},
        {'X', 'X', 'O', 'X'},
        {'X', 'O', 'X', 'X'}
    };

    int n = mat.size();
    int m = mat[0].size();

    Solution obj;

    vector<vector<char>> ans = obj.fill(n, m, mat);

    cout << "After replacing surrounded regions:" << endl;

    for(auto row : ans) {
        for(auto cell : row) {
            cout << cell << " ";
        }
        cout << endl;
    }

    return 0;
}

/*
Time Complexity: O(N * M)

- Boundary traversal takes O(N + M).
- DFS visits each cell at most once.
- Final matrix traversal takes O(N * M).
- Therefore, TC = O(N * M).

Space Complexity: O(N * M)

- Visited matrix: O(N * M).
- Recursive DFS stack: O(N * M) in the worst case.
- Therefore, SC = O(N * M).
*/
