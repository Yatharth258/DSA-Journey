// Dijkstra's Algorithm - Using Priority Queue


/*
Problem: Dijkstra's Algorithm
GFG - Shortest Path from Source
*/

// NOTE: dijaktra algorithm does not work for negative weights

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    // Find shortest distances from source S
    vector<int> dijkstra(
        int V,
        vector<vector<int>> adj[],
        int S
    ) {

        // Min priority queue: {distance, node}
        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        // Initialize distances
        vector<int> dist(V, 1e9);

        dist[S] = 0;

        pq.push({0, S});

        while (!pq.empty()) {

            int dis = pq.top().first;
            int node = pq.top().second;

            pq.pop();

            // Explore neighbours
            for (auto it : adj[node]) {

                int adjNode = it[0];
                int edgeWeight = it[1];

                // Relaxation
                if (dis + edgeWeight < dist[adjNode]) {

                    dist[adjNode] = dis + edgeWeight;

                    pq.push({dist[adjNode], adjNode});
                }
            }
        }

        return dist;
    }
};

int main() {

    Solution obj;

    // Hardcoded sample input
    int V = 5;
    int S = 0;

    vector<vector<int>> adj[V];

    // Undirected weighted graph
    adj[0].push_back({1, 2});
    adj[1].push_back({0, 2});

    adj[0].push_back({2, 4});
    adj[2].push_back({0, 4});

    adj[1].push_back({2, 1});
    adj[2].push_back({1, 1});

    adj[1].push_back({3, 7});
    adj[3].push_back({1, 7});

    adj[2].push_back({4, 3});
    adj[4].push_back({2, 3});

    adj[3].push_back({4, 1});
    adj[4].push_back({3, 1});

    vector<int> ans = obj.dijkstra(V, adj, S);

    cout << "Shortest distances from source " << S << ":\n";

    for (int i = 0; i < V; i++) {
        cout << ans[i] << " ";
    }

    cout << endl;

    return 0;
}

/*
Expected Output:
Shortest distances from source 0:
0 2 3 9 6

Time Complexity: O((V + E) log V)
Space Complexity: O(V + E)

V = number of vertices
E = number of edges
*/
