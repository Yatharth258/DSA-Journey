// Number of Distinct Islands 


#include <bits/stdc++.h>
using namespace std;

class Solution {
private:

    void dfs(int row, int col, vector<vector<int>>& vis,
             vector<vector<int>>& grid,
             vector<pair<int, int>>& vec,
             int row0, int col0) {

        vis[row][col] = 1;

        // Store relative coordinates instead of absolute coordinates
        vec.push_back({row - row0, col - col0});

        int n = grid.size();
        int m = grid[0].size();

        int delrow[] = {-1, 0, +1, 0};
        int delcol[] = {0, -1, 0, +1};

        for(int i = 0; i < 4; i++) {

            int nrow = row + delrow[i];
            int ncol = col + delcol[i];

            if(nrow >= 0 && nrow < n &&
               ncol >= 0 && ncol < m &&
               !vis[nrow][ncol] && grid[nrow][ncol] == 1) {

                dfs(nrow, ncol, vis, grid, vec, row0, col0);
            }
        }
    }

public:

    // Function to count distinct islands based on their shapes
    int countDistinctIslands(vector<vector<int>>& grid) {

        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));

        set<vector<pair<int, int>>> st;

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                if(!vis[i][j] && grid[i][j] == 1) {

                    vector<pair<int, int>> vec;

                    dfs(i, j, vis, grid, vec, i, j);

                    st.insert(vec);
                }
            }
        }

        return st.size();
    }
};

int main() {

    vector<vector<int>> grid = {
        {1, 1, 0, 0, 0},
        {1, 0, 0, 1, 1},
        {0, 0, 0, 1, 0},
        {0, 1, 0, 0, 0},
        {1, 0, 1, 0, 0}
    };

    Solution obj;

    cout << "Number of Distinct Islands: "
         << obj.countDistinctIslands(grid) << endl;

    return 0;
}

/*
Time Complexity: O(N * M * log K)

- Every cell is visited at most once: O(N * M).
- Each island's coordinate vector is inserted into a set.
- Set insertion takes O(K * log K) in the worst case,
  where K is the number of islands.
- Overall upper bound: O(N * M * log(N * M)).

Space Complexity: O(N * M)

- Visited matrix: O(N * M).
- Set stores island coordinate vectors: O(N * M).
- Recursive DFS stack: O(N * M) in the worst case.
*/
