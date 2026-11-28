/*
Problem: Dijkstra Algorithm using Set (GFG)

Time Complexity: O((V + E) log V)
Space Complexity: O(V + E)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> dijkstra(int V, vector<vector<int>> adj[], int S) {

        set<pair<int, int>> st;  // {distance, node}

        vector<int> dist(V, 1e9);

        st.insert({0, S});
        dist[S] = 0;

        while (!st.empty()) {

            auto it = *(st.begin());

            int dis = it.first;
            int node = it.second;

            st.erase(it);

            for (auto it : adj[node]) {

                int adjNode = it[0];
                int edgeWeight = it[1];

                if (dis + edgeWeight < dist[adjNode]) {

                    // Remove the previous distance-node pair
                    if (dist[adjNode] != 1e9) {
                        st.erase({dist[adjNode], adjNode});
                    }

                    dist[adjNode] = dis + edgeWeight;

                    st.insert({dist[adjNode], adjNode});
                }
            }
        }

        return dist;
    }
};

int main() {

    int V = 5;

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

    int S = 0;

    Solution obj;

    vector<int> result = obj.dijkstra(V, adj, S);

    cout << "Shortest distances from source " << S << ":\n";

    for (int i = 0; i < V; i++) {
        cout << result[i] << " ";
    }

    return 0;
}

