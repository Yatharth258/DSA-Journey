//only valid for directed graphs


/*
Kosaraju's Algorithm
Count Strongly Connected Components (SCCs)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    // First DFS: store nodes according to finishing time
    void dfs(int node, vector<int>& vis,
             vector<vector<int>>& adj, stack<int>& st) {

        vis[node] = 1;

        for (auto it : adj[node]) {
            if (!vis[it]) {
                dfs(it, vis, adj, st);
            }
        }

        // Push after visiting all neighbours
        st.push(node);
    }

    // Second DFS: traverse the reversed graph
    void dfs3(int node, vector<int>& vis,
              vector<vector<int>>& adjT) {

        vis[node] = 1;

        for (auto it : adjT[node]) {
            if (!vis[it]) {
                dfs3(it, vis, adjT);
            }
        }
    }

public:
    int kosaraju(int V, vector<vector<int>>& adj) {

        vector<int> vis(V, 0);
        stack<int> st;

        // Step 1: First DFS
        for (int i = 0; i < V; i++) {
            if (!vis[i]) {
                dfs(i, vis, adj, st);
            }
        }

        // Step 2: Reverse the graph
        vector<vector<int>> adjT(V);

        for (int i = 0; i < V; i++) {
            for (auto it : adj[i]) {
                adjT[it].push_back(i);
            }
        }

        // Step 3: DFS on reversed graph in stack order
        fill(vis.begin(), vis.end(), 0);

        int scc = 0;

        while (!st.empty()) {
            int node = st.top();
            st.pop();

            if (!vis[node]) {
                scc++;
                dfs3(node, vis, adjT);
            }
        }

        return scc;
    }
};

int main() {
    Solution sol;

    int V = 5;

    vector<vector<int>> adj(V);

    // SCC 1: 0 -> 1 -> 2 -> 0
    adj[0].push_back(1);
    adj[1].push_back(2);
    adj[2].push_back(0);

    // Edge from SCC 1 to SCC 2
    adj[2].push_back(3);

    // SCC 2: 3 -> 4 -> 3
    adj[3].push_back(4);
    adj[4].push_back(3);

    cout << sol.kosaraju(V, adj) << endl;

    return 0;
}

/*
Time Complexity: O(V + E)
Two DFS traversals and one graph reversal.

Space Complexity: O(V + E)
Reversed graph, visited array, stack and DFS recursion.
*/
