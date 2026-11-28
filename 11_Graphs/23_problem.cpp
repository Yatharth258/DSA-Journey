
/*
Problem: Shortest Path in a Weighted Undirected Graph (GFG)

Time Complexity: O(M log N)
Space Complexity: O(N + M)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> shortestPath(int n, int m, vector<vector<int>>& edges) {

        vector<pair<int, int>> adj[n + 1];

        // Build undirected graph
        for (auto it : edges) {
            adj[it[0]].push_back({it[1], it[2]});
            adj[it[1]].push_back({it[0], it[2]});
        }

        // Min Heap: {distance, node}
        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        vector<int> dist(n + 1, 1e9);
        vector<int> parent(n + 1);

        // Initially, every node is its own parent
        for (int i = 1; i <= n; i++) {
            parent[i] = i;
        }

        // Source node is 1
        dist[1] = 0;
        pq.push({0, 1});

        while (!pq.empty()) {

            auto it = pq.top();

            int dis = it.first;
            int node = it.second;

            pq.pop();

            for (auto it : adj[node]) {

                int adjNode = it.first;
                int edgeWeight = it.second;

                if (dis + edgeWeight < dist[adjNode]) {

                    dist[adjNode] = dis + edgeWeight;

                    pq.push({dist[adjNode], adjNode});

                    // Store the previous node
                    parent[adjNode] = node;
                }
            }
        }

        // Destination is unreachable
        if (dist[n] == 1e9) {
            return {-1};
        }

        // Reconstruct shortest path
        vector<int> path;

        int node = n;

        while (parent[node] != node) {
            path.push_back(node);
            node = parent[node];
        }

        // Add source node
        path.push_back(1);

        reverse(path.begin(), path.end());

        // GFG expects distance first, then path nodes
        path.insert(path.begin(), dist[n]);

        return path;
    }
};

int main() {

    int n = 5;
    int m = 6;

    vector<vector<int>> edges = {
        {1, 2, 2},
        {2, 5, 5},
        {2, 3, 4},
        {1, 4, 1},
        {4, 3, 3},
        {3, 5, 1}
    };

    Solution obj;

    vector<int> result = obj.shortestPath(n, m, edges);

    cout << "Shortest path result: ";

    for (int x : result) {
        cout << x << " ";
    }

    return 0;
}

/*
Expected Output:
5 1 4 3 5

Meaning:
Shortest distance = 5
Path = 1 -> 4 -> 3 -> 5
*/
