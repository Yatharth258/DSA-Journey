
#include <bits/stdc++.h>
using namespace std;

// Problem: Number of Operations to Make Network Connected

class DisjointSet {
public:
    vector<int> rank, parent, size;

    DisjointSet(int n) {
        rank.resize(n, 0);
        parent.resize(n);
        size.resize(n, 1);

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

    void unionByRank(int u, int v) {

        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);

        if (ulp_u == ulp_v) {
            return;
        }

        if (rank[ulp_u] < rank[ulp_v]) {
            parent[ulp_u] = ulp_v;
        }
        else if (rank[ulp_v] < rank[ulp_u]) {
            parent[ulp_v] = ulp_u;
        }
        else {
            parent[ulp_v] = ulp_u;
            rank[ulp_u]++;
        }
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
public:
    int Solve(int n, vector<vector<int>>& edges) {

        DisjointSet ds(n);

        int cntExtras = 0;

        // Count extra edges
        for (auto it : edges) {

            int u = it[0];
            int v = it[1];

            if (ds.findUPar(u) == ds.findUPar(v)) {
                cntExtras++;
            }
            else {
                ds.unionBySize(u, v);
            }
        }

        // Count connected components
        int cntC = 0;

        for (int i = 0; i < n; i++) {
            if (ds.parent[i] == i) {
                cntC++;
            }
        }

        // Required edges to connect all components
        int ans = cntC - 1;

        if (cntExtras >= ans) {
            return ans;
        }

        return -1;
    }
};

int main() {

    int n = 4;

    vector<vector<int>> edges = {
        {0, 1},
        {0, 2},
        {1, 2}
    };

    Solution obj;

    cout << obj.Solve(n, edges);

    return 0;
}

// Time Complexity: O(E * α(N) + N)
// We process E edges using DSU operations and then
// traverse N nodes to count connected components.

// Space Complexity: O(N)
// DSU stores parent, rank, and size arrays.
