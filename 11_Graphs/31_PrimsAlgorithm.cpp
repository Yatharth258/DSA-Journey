
#include <bits/stdc++.h>
using namespace std;

// Problem: Minimum Spanning Tree using Prim's Algorithm

class Solution {
public:
    int spanningTree(int V, vector<vector<int>> adj[]) {

        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        vector<int> vis(V, 0);

        int sum = 0;

        // Start from node 0 with weight 0
        pq.push({0, 0});

        while (!pq.empty()) {

            auto it = pq.top();
            pq.pop();

            int node = it.second;
            int wt = it.first;

            // Already included in MST
            if (vis[node] == 1) {
                continue;
            }

            // Add this node and edge weight to MST
            vis[node] = 1;
            sum += wt;

            // Explore adjacent nodes
            for (auto it : adj[node]) {

                int adjNode = it[0];
                int edW = it[1];

                if (!vis[adjNode]) {
                    pq.push({edW, adjNode});
                }
            }
        }

        return sum;
    }
};

int main() {

    int V = 5;

    vector<vector<int>> adj[V];

    // Undirected weighted graph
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

    cout << obj.spanningTree(V, adj);

    return 0;
}

// Time Complexity: O(E log E)
// Edges may be inserted into and removed from the priority
// queue, with heap operations taking logarithmic time.

// Space Complexity: O(V + E)
// The adjacency list stores E edges, and the priority queue
// and visited array require additional space.
