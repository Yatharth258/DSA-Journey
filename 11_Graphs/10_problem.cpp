//Distance of nearest cell having 1
//You are given a binary matrix , and in that matrix 4 directionalnal movememnt is possible
//you need to find distance of each cell from the one



#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    // Function to find distance of nearest 1 in the grid for each cell
    vector<vector<int>> nearest(vector<vector<int>>& grid) {

        int n = grid.size();
        int m = grid[0].size();

        vector<vector<int>> vis(n, vector<int>(m, 0));
        vector<vector<int>> dist(n, vector<int>(m, 0));

        queue<pair<pair<int, int>, int>> q;

        // Insert all cells containing 1 into the queue
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {

                if(grid[i][j] == 1) {
                    vis[i][j] = 1;
                    q.push({{i, j}, 0});
                }
            }
        }

        int delrow[] = {-1, 0, +1, 0};
        int delcol[] = {0, +1, 0, -1};

        // Multi-source BFS
        while(!q.empty()) {

            int row = q.front().first.first;
            int col = q.front().first.second;
            int steps = q.front().second;

            q.pop();

            dist[row][col] = steps;

            for(int i = 0; i < 4; i++) {

                int nrow = row + delrow[i];
                int ncol = col + delcol[i];

                if(nrow >= 0 && nrow < n &&
                   ncol >= 0 && ncol < m &&
                   vis[nrow][ncol] == 0) {

                    vis[nrow][ncol] = 1;

                    q.push({{nrow, ncol}, steps + 1});
                }
            }
        }

        return dist;
    }
};

int main() {

    vector<vector<int>> grid = {
        {0, 0, 0},
        {0, 1, 0},
        {1, 0, 1}
    };

    Solution obj;

    vector<vector<int>> ans = obj.nearest(grid);

    cout << "Distance of nearest 1:" << endl;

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

- Initially, we traverse the entire grid to find all cells containing 1.
- Every cell enters the queue at most once.
- Each cell checks 4 neighbouring cells.
- Therefore, TC = O(N * M).

Space Complexity: O(N * M)

- Visited matrix: O(N * M).
- Distance matrix: O(N * M).
- Queue: O(N * M) in the worst case.
- Therefore, SC = O(N * M).
*/
