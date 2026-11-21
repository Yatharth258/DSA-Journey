//Number of enclaves


#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    // Function to count land cells from which we cannot walk off the boundary
    int numberOfEnclaves(vector<vector<int>>& grid) {

        queue<pair<int, int>> q;

        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));

        // Traverse boundary cells: first row, first column, last row, last column
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                if(i == 0 || j == 0 || i == n-1 || j == m-1) {

                    if(grid[i][j] == 1) {

                        q.push({i, j});
                        vis[i][j] = 1;
                    }
                }
            }
        }

        int delrow[] = {-1, 0, +1, 0};
        int delcol[] = {0, +1, 0, -1};

        // BFS traversal
        while(!q.empty()) {

            int row = q.front().first;
            int col = q.front().second;

            q.pop();

            // Traverse all 4 directions
            for(int i = 0; i < 4; i++) {

                int nrow = row + delrow[i];
                int ncol = col + delcol[i];

                if(nrow >= 0 && nrow < n &&
                   ncol >= 0 && ncol < m &&
                   vis[nrow][ncol] == 0 &&
                   grid[nrow][ncol] == 1) {

                    q.push({nrow, ncol});
                    vis[nrow][ncol] = 1;
                }
            }
        }

        // Count remaining unvisited land cells
        int cnt = 0;

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                if(grid[i][j] == 1 && vis[i][j] == 0) {
                    cnt++;
                }
            }
        }

        return cnt;
    }
};

int main() {

    vector<vector<int>> grid = {
        {0, 0, 0, 0},
        {1, 0, 1, 0},
        {0, 1, 1, 0},
        {0, 0, 0, 0}
    };

    Solution obj;

    cout << "Number of Enclaves: "
         << obj.numberOfEnclaves(grid) << endl;

    return 0;
}

/*
Time Complexity: O(N * M)

- Boundary traversal: O(N * M).
- BFS visits each cell at most once.
- Final traversal: O(N * M).
- Therefore, TC = O(N * M).

Space Complexity: O(N * M)

- Visited matrix: O(N * M).
- BFS queue: O(N * M) in the worst case.
- Therefore, SC = O(N * M).
*/
