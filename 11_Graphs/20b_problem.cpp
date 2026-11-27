
/*
Problem: Shortest Path in an Undirected Graph
GFG - Shortest Path with Unit Weights
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> shortestPath(vector<vector<int>>& edges,
                             int N, int M, int src) {

        // Step 1: Create adjacency list
        vector<int> adj[N];

        for (auto it : edges) {
            int u = it[0];
            int v = it[1];

            // Undirected graph
            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        // Step 2: Initialize distances
        vector<int> dist(N, 1e9);

        dist[src] = 0;

        // Step 3: BFS
        queue<int> q;
        q.push(src);

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            for (auto it : adj[node]) {

                if (dist[node] + 1 < dist[it]) {

                    dist[it] = dist[node] + 1;
                    q.push(it);
                }
            }
        }

        // Step 4: Prepare answer
        vector<int> ans(N, -1);

        for (int i = 0; i < N; i++) {
            if (dist[i] != 1e9) {
                ans[i] = dist[i];
            }
        }

        return ans;
    }
};

int main() {

    Solution obj;

    // Hardcoded sample input
    int N = 6;
    int M = 7;
    int src = 0;

    vector<vector<int>> edges = {
        {0, 1},
        {0, 2},
        {1, 3},
        {2, 3},
        {3, 4},
        {4, 5},
        {1, 5}
    };

    vector<int> ans = obj.shortestPath(edges, N, M, src);

    cout << "Shortest distances from source " << src << ":\n";

    for (int i = 0; i < N; i++) {
        cout << ans[i] << " ";
    }

    cout << endl;

    return 0;
}

/*
Expected Output:
Shortest distances from source 0:
0 1 1 2 3 2

Time Complexity: O(N + M)
Space Complexity: O(N + M)

N = number of vertices
M = number of edges
*/
