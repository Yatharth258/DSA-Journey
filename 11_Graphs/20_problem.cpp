//Shortest path in directed acyclic graph(DAG) but this time edges are weighted
//you will we given the initail source and you need to find out the shrtest distance for each node from that souce


/*
Problem: Shortest Path in a Directed Acyclic Graph (DAG)
GFG - Shortest Path in DAG
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    // Step 1: Topological Sort using DFS
    void topoSort(int node, vector<pair<int, int>> adj[],
                  vector<int>& vis, stack<int>& st) {

        vis[node] = 1;

        for (auto it : adj[node]) {
            int v = it.first;

            if (!vis[v]) {
                topoSort(v, adj, vis, st);
            }
        }

        // Push after visiting all neighbours
        st.push(node);
    }

public:
    vector<int> shortestPath(int N, int M, vector<vector<int>>& edges) {

        // Step 1: Create adjacency list
        vector<pair<int, int>> adj[N];

        for (int i = 0; i < M; i++) {

            int u = edges[i][0];
            int v = edges[i][1];
            int wt = edges[i][2];

            adj[u].push_back({v, wt});
        }

        // Step 2: Find topological ordering
        vector<int> vis(N, 0);
        stack<int> st;

        for (int i = 0; i < N; i++) {
            if (!vis[i]) {
                topoSort(i, adj, vis, st);
            }
        }

        // Step 3: Initialize distances
        vector<int> dist(N, INT_MAX);

        dist[0] = 0;

        // Step 4: Relax edges in topological order
        while (!st.empty()) {

            int node = st.top();
            st.pop();

            // Important: Skip unreachable nodes
            if (dist[node] == INT_MAX) {
                continue;
            }

            for (auto it : adj[node]) {

                int v = it.first;
                int wt = it.second;

                if (dist[node] + wt < dist[v]) {
                    dist[v] = dist[node] + wt;
                }
            }
        }

        // Step 5: Convert unreachable distances to -1
        for (int i = 0; i < N; i++) {
            if (dist[i] == INT_MAX) {
                dist[i] = -1;
            }
        }

        return dist;
    }
};

int main() {

    Solution obj;

    // Hardcoded sample input
    int N = 6;
    int M = 7;

    vector<vector<int>> edges = {
        {0, 1, 2},
        {0, 4, 1},
        {1, 2, 3},
        {4, 2, 2},
        {4, 5, 4},
        {2, 3, 6},
        {5, 3, 1}
    };

    vector<int> ans = obj.shortestPath(N, M, edges);

    cout << "Shortest distances from node 0:\n";

    for (int i = 0; i < N; i++) {
        cout << ans[i] << " ";
    }

    cout << endl;

    return 0;
}

/*
Expected Output:
Shortest distances from node 0:
0 2 3 6 1 5

Time Complexity: O(N + M)
Space Complexity: O(N + M)

N = number of vertices
M = number of edges
*/
