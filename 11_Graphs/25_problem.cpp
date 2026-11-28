
/*
Problem: Cheapest Flights Within K Stops (LeetCode 787)

Time Complexity: O(K * E)
Space Complexity: O(N + E)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights,
                          int src, int dst, int K) {

        vector<pair<int, int>> adj[n];

        // Build directed graph
        for (auto it : flights) {
            adj[it[0]].push_back({it[1], it[2]});
        }

        // dist[node] = cheapest cost found so far
        vector<int> dist(n, 1e9);
        dist[src] = 0;

        // At most K + 1 flights are allowed
        for (int stops = 0; stops <= K; stops++) {

            // Copy prevents using more than one flight
            // in the same iteration
            vector<int> temp = dist;

            for (int node = 0; node < n; node++) {

                if (dist[node] == 1e9) continue;

                for (auto it : adj[node]) {

                    int adjNode = it.first;
                    int edgeWeight = it.second;

                    temp[adjNode] = min(
                        temp[adjNode],
                        dist[node] + edgeWeight
                    );
                }
            }

            dist = temp;
        }

        if (dist[dst] == 1e9) {
            return -1;
        }

        return dist[dst];
    }
};

int main() {

    int n = 4;

    vector<vector<int>> flights = {
        {0, 1, 100},
        {1, 2, 100},
        {2, 3, 100},
        {0, 2, 500}
    };

    int src = 0;
    int dst = 3;
    int K = 1;

    Solution obj;

    cout << "Cheapest price: "
         << obj.findCheapestPrice(n, flights, src, dst, K);

    return 0;
}

/*
Expected Output:
Cheapest price: 600
*/
