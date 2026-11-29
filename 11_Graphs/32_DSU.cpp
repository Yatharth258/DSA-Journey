
#include <bits/stdc++.h>
using namespace std;

// Problem: Disjoint Set Union (DSU)
// Techniques: Union by Rank + Path Compression

class DisjointSet {
    vector<int> rank, parent;

public:
    DisjointSet(int n) {
        rank.resize(n + 1, 0);
        parent.resize(n + 1);

        for (int i = 0; i <= n; i++) {
            parent[i] = i;
        }
    }

    // Find the ultimate parent of a node
    int findUPar(int node) {

        if (node == parent[node]) {
            return node;
        }

        // Path compression
        return parent[node] = findUPar(parent[node]);
    }

    // Merge two components using rank
    void unionByRank(int u, int v) {

        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);

        // Already in the same component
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
};

int main() {

    DisjointSet ds(7);

    ds.unionByRank(1, 2);
    ds.unionByRank(2, 3);

    ds.unionByRank(4, 5);
    ds.unionByRank(6, 7);

    ds.unionByRank(5, 6);

    // Check whether 3 and 7 belong to the same component
    if (ds.findUPar(3) == ds.findUPar(7)) {
        cout << "Same\n";
    }
    else {
        cout << "Not same\n";
    }

    // Merge the components containing 3 and 7
    ds.unionByRank(3, 7);

    // Check again
    if (ds.findUPar(3) == ds.findUPar(7)) {
        cout << "Same\n";
    }
    else {
        cout << "Not same\n";
    }

    return 0;
}

// Time Complexity: O(α(N)) amortized per operation
// Union by Rank and Path Compression make operations
// nearly constant time. α(N) is the inverse Ackermann function.

// Space Complexity: O(N)
// The parent and rank arrays store information for N nodes.
