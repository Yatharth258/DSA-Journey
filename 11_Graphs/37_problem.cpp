
#include <bits/stdc++.h>
using namespace std;

// Problem: Making a Large Island (MaxConnection)
// Approach: DSU + Unique neighbouring components

class DisjointSet {
public:
    vector<int> size, parent;

    DisjointSet(int n) {
        size.resize(n, 1);
        parent.resize(n);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int findUPar(int node) {
        if (node == parent[node]) {
            return node;
        }

        return parent[node] = findUPar(parent[node]);
    }

    void unionBySize(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);

        if (ulp_u == ulp_v) {
            return;
        }

        if (size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};

class Solution {
private:
    bool isValid(int newr, int newc, int n) {
        return newr >= 0 && newr < n &&
               newc >= 0 && newc < n;
    }

public:
    int MaxConnection(vector<vector<int>>& grid) {

        int n = grid.size();

        DisjointSet ds(n * n);

        int dr[] = {-1, 0, 1, 0};
        int dc[] = {0, -1, 0, 1};

        // Step 1: Connect all neighbouring land cells
        for (int row = 0; row < n; row++) {
            for (int col = 0; col < n; col++) {

                if (grid[row][col] == 0) {
                    continue;
                }

                for (int ind = 0; ind < 4; ind++) {

                    int newr = row + dr[ind];
                    int newc = col + dc[ind];

                    if (isValid(newr, newc, n) &&
                        grid[newr][newc] == 1) {

                        int nodeNo = row * n + col;
                        int adjNodeNo = newr * n + newc;

                        ds.unionBySize(nodeNo, adjNodeNo);
                    }
                }
            }
        }

        int mx = 0;

        // Step 2: Try converting each 0 into 1
        for (int row = 0; row < n; row++) {
            for (int col = 0; col < n; col++) {

                if (grid[row][col] == 1) {
                    continue;
                }

                set<int> components;

                for (int ind = 0; ind < 4; ind++) {

                    int newr = row + dr[ind];
                    int newc = col + dc[ind];

                    if (isValid(newr, newc, n) &&
                        grid[newr][newc] == 1) {

                        int adjNodeNo = newr * n + newc;

                        components.insert(ds.findUPar(adjNodeNo));
                    }
                }

                int sizeTotal = 1;  // The 0 we are converting

                for (auto it : components) {
                    sizeTotal += ds.size[it];
                }

                mx = max(mx, sizeTotal);
            }
        }

        // Step 3: Handle grid containing only 1s
        for (int cellNo = 0; cellNo < n * n; cellNo++) {

            if (grid[cellNo / n][cellNo % n] == 1) {
                int root = ds.findUPar(cellNo);
                mx = max(mx, ds.size[root]);
            }
        }

        return mx;
    }
};

int main() {

    vector<vector<int>> grid = {
        {1, 0},
        {0, 1}
    };

    Solution obj;

    cout << obj.MaxConnection(grid);

    return 0;
}

// Time Complexity: O(N^2 * α(N))
// We process N^2 cells, checking 4 neighbours and performing
// DSU operations. Set operations are bounded by 4 neighbours.

// Space Complexity: O(N^2)
// DSU stores parent and size for N^2 cells.
