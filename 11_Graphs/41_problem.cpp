
/*
Articulation Points in a Graph
Tarjan's Algorithm
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    int timer = 1;

    void dfs(int node, int parent,
             vector<int>& vis,
             vector<int>& tin,
             vector<int>& low,
             vector<int>& mark,
             vector<vector<int>>& adj) {

        vis[node] = 1;

        tin[node] = low[node] = timer;
        timer++;

        int child = 0;

        for (auto it : adj[node]) {

            if (it == parent) continue;

            if (!vis[it]) {

                dfs(it, node, vis, tin, low, mark, adj);

                low[node] = min(low[node], low[it]);

                // Articulation point condition for non-root
                if (low[it] >= tin[node] && parent != -1) {
                    mark[node] = 1;
                }

                child++;
            }
            else {
                low[node] = min(low[node], tin[it]);
            }
        }

        // Root condition
        if (child > 1 && parent == -1) {
            mark[node] = 1;
        }
    }

public:
    vector<int> articulationPoints(
        int n, vector<vector<int>>& adj) {

        timer = 1;

        vector<int> vis(n, 0);
        vector<int> tin(n);
        vector<int> low(n);
        vector<int> mark(n, 0);

        for (int i = 0; i < n; i++) {
            if (!vis[i]) {
                dfs(i, -1, vis, tin, low, mark, adj);
            }
        }

        vector<int> ans;

        for (int i = 0; i < n; i++) {
            if (mark[i]) {
                ans.push_back(i);
            }
        }

        // GFG convention: if no articulation point exists,
        // return {-1}
        if (ans.empty()) {
            return {-1};
        }

        return ans;
    }
};

int main() {
    Solution sol;

    int n = 5;

    vector<vector<int>> adj(n);

    // Undirected graph
    adj[0] = {1, 2};
    adj[1] = {0, 2, 3};
    adj[2] = {0, 1};
    adj[3] = {1, 4};
    adj[4] = {3};

    vector<int> ans = sol.articulationPoints(n, adj);

    cout << "Articulation points: ";

    for (int node : ans) {
        cout << node << " ";
    }

    cout << endl;

    return 0;
}

/*
Time Complexity: O(V + E)
DFS traverses every vertex and edge once.

Space Complexity: O(V + E)
Adjacency list takes O(V + E), while visited, tin, low,
mark and recursion stack take O(V).
*/
