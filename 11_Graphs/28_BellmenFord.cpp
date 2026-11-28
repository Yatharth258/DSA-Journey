
#include <bits/stdc++.h>
using namespace std;

// Problem: Bellman-Ford Algorithm

class Solution {
public:
    vector<int> bellman_ford(int V, vector<vector<int>>& edges, int S) {

        vector<int> dist(V, 1e8);
        dist[S] = 0;

        // Relax all edges V-1 times
        for (int i = 0; i < V - 1; i++) {

            for (auto it : edges) {

                int u = it[0];
                int v = it[1];
                int wt = it[2];

                if (dist[u] != 1e8 && dist[u] + wt < dist[v]) {
                    dist[v] = dist[u] + wt;
                }
            }
        }

        // Check for negative weight cycle
        for (auto it : edges) {

            int u = it[0];
            int v = it[1];
            int wt = it[2];

            if (dist[u] != 1e8 && dist[u] + wt < dist[v]) {
                return {-1};
            }
        }

        return dist;
    }
};

int main() {

    int V = 5;
    int S = 0;

    // Each edge: {u, v, weight}
    vector<vector<int>> edges = {
        {0, 1, 5},
        {1, 2, -2},
        {2, 3, 3},
        {0, 3, 10},
        {3, 4, 1}
    };

    Solution obj;

    vector<int> ans = obj.bellman_ford(V, edges, S);

    for (int x : ans) {
        cout << x << " ";
    }

    cout << endl;

    return 0;
}

// Time Complexity: O(V * E)
// We relax all E edges V-1 times, then perform one more
// pass over E edges to check for a negative weight cycle.

// Space Complexity: O(V)
// The distance array stores the shortest distance for each vertex.
