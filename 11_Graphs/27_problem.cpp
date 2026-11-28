
/*
Problem: Number of Ways to Arrive at Destination (LeetCode 1976)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {

        vector<pair<int, int>> adj[n];

        // Build undirected weighted graph
        for (auto it : roads) {
            adj[it[0]].push_back({it[1], it[2]});
            adj[it[1]].push_back({it[0], it[2]});
        }

        // Min Heap: {distance, node}
        priority_queue<
            pair<long long, int>,
            vector<pair<long long, int>>,
            greater<pair<long long, int>>
        > pq;

        vector<long long> dist(n, 1e18);
        vector<int> ways(n, 0);

        int mod = 1e9 + 7;

        // Source node
        dist[0] = 0;
        ways[0] = 1;

        pq.push({0, 0});

        while (!pq.empty()) {

            long long dis = pq.top().first;
            int node = pq.top().second;

            pq.pop();

            // Ignore outdated distance
            if (dis > dist[node]) continue;

            for (auto it : adj[node]) {

                int adjNode = it.first;
                int edgeWeight = it.second;

                long long newDist = dis + edgeWeight;

                // Found a shorter path
                if (newDist < dist[adjNode]) {

                    dist[adjNode] = newDist;

                    pq.push({newDist, adjNode});

                    ways[adjNode] = ways[node];
                }

                // Found another path with equal shortest distance
                else if (newDist == dist[adjNode]) {

                    ways[adjNode] =
                        (ways[adjNode] + ways[node]) % mod;
                }
            }
        }

        return ways[n - 1];
    }
};

int main() {

    int n = 7;

    vector<vector<int>> roads = {
        {0, 6, 7},
        {0, 1, 2},
        {1, 2, 3},
        {1, 3, 3},
        {6, 3, 3},
        {3, 5, 1},
        {6, 5, 1},
        {2, 5, 1},
        {0, 4, 5},
        {4, 6, 2}
    };

    Solution obj;

    cout << "Number of shortest paths: "
         << obj.countPaths(n, roads);

    return 0;
}

/*
Expected Output:
Number of shortest paths: 4

Time Complexity: O((N + E) * log N)
Dijkstra processes nodes and edges using a min heap.

Space Complexity: O(N + E)
Adjacency list, distance array, ways array, and priority queue
store graph and algorithm information.
*/
