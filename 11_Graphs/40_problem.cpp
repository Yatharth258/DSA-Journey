
/*
LeetCode 1192 - Critical Connections in a Network
Tarjan's Algorithm - Bridges
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int timer = 1;

    void dfs(int node, int parent,
             vector<int>& vis,
             vector<vector<int>>& adj,
             vector<int>& tin,
             vector<int>& low,
             vector<vector<int>>& bridges) {

        vis[node] = 1;

        tin[node] = low[node] = timer;
        timer++;

        for (auto it : adj[node]) {

            // Skip the edge to parent
            if (it == parent) continue;

            if (vis[it] == 0) {

                dfs(it, node, vis, adj, tin, low, bridges);

                // Update low using child's low value
                low[node] = min(low[node], low[it]);

                // Bridge condition
                if (low[it] > tin[node]) {
                    bridges.push_back({node, it});
                }
            }
            else {
                // Back edge: update using discovery time
                low[node] = min(low[node], tin[it]);
            }
        }
    }

public:
    vector<vector<int>> criticalConnections(
        int n, vector<vector<int>>& connections) {

        timer = 1;

        vector<vector<int>> adj(n);

        for (auto it : connections) {
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
        }

        vector<int> vis(n, 0);
        vector<int> tin(n);
        vector<int> low(n);

        vector<vector<int>> bridges;

        // Handle disconnected graphs too
        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                dfs(i, -1, vis, adj, tin, low, bridges);
            }
        }

        return bridges;
    }
};

int main() {
    Solution sol;

    int n = 4;

    vector<vector<int>> connections = {
        {0, 1},
        {1, 2},
        {2, 0},
        {1, 3}
    };

    vector<vector<int>> bridges =
        sol.criticalConnections(n, connections);

    cout << "Critical connections:\n";

    for (auto it : bridges) {
        cout << it[0] << " - " << it[1] << endl;
    }

    return 0;
}

/*
Time Complexity: O(V + E)
DFS visits every vertex and edge a constant number of times.

Space Complexity: O(V + E)
Adjacency list uses O(V + E); DFS arrays and recursion use O(V).
*/
