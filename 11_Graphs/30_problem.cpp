
#include <bits/stdc++.h>
using namespace std;

// Problem: Find the City With the Smallest Number of Neighbors
// at a Threshold Distance (LeetCode 1334)

class Solution {
public:
    int findTheCity(int n, int m, vector<vector<int>>& edges,
                    int distanceThreshold) {

        vector<vector<int>> dist(n, vector<int>(n, INT_MAX));

        // Initialize direct edges
        for (auto it : edges) {
            int u = it[0];
            int v = it[1];
            int wt = it[2];

            dist[u][v] = wt;
            dist[v][u] = wt;
        }

        // Distance from a city to itself
        for (int i = 0; i < n; i++) {
            dist[i][i] = 0;
        }

        // Floyd-Warshall
        for (int k = 0; k < n; k++) {
            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {

                    if (dist[i][k] == INT_MAX ||
                        dist[k][j] == INT_MAX) {
                        continue;
                    }

                    dist[i][j] = min(
                        dist[i][j],
                        dist[i][k] + dist[k][j]
                    );
                }
            }
        }

        int cntCity = n;
        int cityNo = -1;

        // Count reachable cities for every city
        for (int city = 0; city < n; city++) {

            int cnt = 0;

            for (int adjCity = 0; adjCity < n; adjCity++) {

                if (dist[city][adjCity] <= distanceThreshold) {
                    cnt++;
                }
            }

            // <= ensures that in a tie, the larger city index wins
            if (cnt <= cntCity) {
                cntCity = cnt;
                cityNo = city;
            }
        }

        return cityNo;
    }
};

int main() {

    int n = 4;
    int m = 4;
    int distanceThreshold = 4;

    vector<vector<int>> edges = {
        {0, 1, 3},
        {1, 2, 1},
        {1, 3, 4},
        {2, 3, 1}
    };

    Solution obj;

    cout << obj.findTheCity(n, m, edges, distanceThreshold);

    return 0;
}

// Time Complexity: O(V^3 + V^2) = O(V^3)
// Floyd-Warshall takes O(V^3). Counting reachable cities
// for every city takes O(V^2).

// Space Complexity: O(V^2)
// The distance matrix stores shortest distances between
// every pair of vertices.
