
#include <bits/stdc++.h>
using namespace std;

// Problem: Minimum Spanning Tree using Kruskal's Algorithm
// DSU: Union by Size + Path Compression

class DisjointSet {
    vector<int> size, parent;

public:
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
public:
    int spanningTree(int V, vector<vector<vector<int>>>& adj) {

        vector<pair<int, pair<int, int>>> edges;

        // Collect edges
        for (int i = 0; i < V; i++) {
            for (auto it : adj[i]) {

                int adjNode = it[0];
                int wt = it[1];

                // Store each undirected edge only once
                if (i < adjNode) {
                    edges.push_back({wt, {i, adjNode}});
                }
            }
        }

        // Sort edges by weight
        sort(edges.begin(), edges.end());

        DisjointSet ds(V);

        int mstWt = 0;

        for (auto it : edges) {
            int wt = it.first;
            int u = it.second.first;
            int v = it.second.second;

            if (ds.findUPar(u) != ds.findUPar(v)) {
                mstWt += wt;
                ds.unionBySize(u, v);
            }
        }

        return mstWt;
    }
};

int main() {

    int V = 5;

    // Standard C++ adjacency list
    vector<vector<vector<int>>> adj(V);

    // Edge: {adjacent node, weight}
    adj[0].push_back({1, 2});
    adj[1].push_back({0, 2});

    adj[0].push_back({3, 6});
    adj[3].push_back({0, 6});

    adj[1].push_back({2, 3});
    adj[2].push_back({1, 3});

    adj[1].push_back({3, 8});
    adj[3].push_back({1, 8});

    adj[1].push_back({4, 5});
    adj[4].push_back({1, 5});

    adj[2].push_back({4, 7});
    adj[4].push_back({2, 7});

    Solution obj;

    cout << "Minimum Spanning Tree Weight: "
         << obj.spanningTree(V, adj);

    return 0;
}

// Time Complexity: O(E log E)
// Sorting edges dominates the runtime. DSU operations
// take nearly constant amortized time.

// Space Complexity: O(V + E)
// The edge list stores E edges, and DSU stores V nodes.
