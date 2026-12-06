
/*
LeetCode 787 - Cheapest Flights Within K Stops
BFS Approach
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int CheapestFLight(int n, vector<vector<int>>& flights,
                       int src, int dst, int K) {

        // Create adjacency list
        vector<vector<pair<int, int>>> adj(n);

        for (auto it : flights) {
            adj[it[0]].push_back({it[1], it[2]});
        }

        // {stops, {node, cost}}
        queue<pair<int, pair<int, int>>> q;

        q.push({0, {src, 0}});

        vector<int> dist(n, 1e9);
        dist[src] = 0;

        while (!q.empty()) {

            auto it = q.front();
            q.pop();

            int stops = it.first;
            int node = it.second.first;
            int cost = it.second.second;

            // No need to explore beyond K stops
            if (stops > K) continue;

            for (auto iter : adj[node]) {

                int adjNode = iter.first;
                int edW = iter.second;

                if (cost + edW < dist[adjNode] && stops <= K) {

                    dist[adjNode] = cost + edW;

                    q.push({stops + 1, {adjNode, cost + edW}});
                }
            }
        }

        if (dist[dst] == 1e9) {
            return -1;
        }

        return dist[dst];
    }
};

int main() {
    Solution sol;

    int n = 4;
    int src = 0;
    int dst = 3;
    int K = 1;

    vector<vector<int>> flights = {
        {0, 1, 100},
        {1, 2, 100},
        {2, 3, 100},
        {0, 2, 500},
        {1, 3, 600}
    };

    cout << sol.CheapestFLight(n, flights, src, dst, K) << endl;

    return 0;
}

/*
Time Complexity: O(E * K) in the usual bounded-stop analysis.
Each node can be processed across multiple stop levels;
at most K + 1 flight levels are explored.

Space Complexity: O(V + E * K)
Adjacency list, distance array and queue entries.
*/
