//Check for bipartite graph using DFS traversal


#include <bits/stdc++.h>
using namespace std;

class Solution {
private:

    // DFS to check whether a component is bipartite
    bool dfs(int node, int col, vector<int>& color, vector<int> adj[]) {

        color[node] = col;

        for(auto it : adj[node]) {

            // If adjacent node is not colored
            if(color[it] == -1) {

                // Assign opposite color using DFS
                if(dfs(it, !col, color, adj) == false) {
                    return false;
                }
            }

            // If adjacent node has the same color
            else if(color[it] == col) {

                return false;
            }
        }

        return true;
    }

public:

    // Function to check whether a graph is bipartite
    bool isBipartite(int V, vector<int> adj[]) {

        vector<int> color(V, -1);

        // Check all components
        for(int i = 0; i < V; i++) {

            if(color[i] == -1) {

                if(dfs(i, 0, color, adj) == false) {
                    return false;
                }
            }
        }

        return true;
    }
};

int main() {

    int V = 5;

    vector<int> adj[V];

    // Undirected graph
    adj[0].push_back(1);
    adj[1].push_back(0);

    adj[1].push_back(2);
    adj[2].push_back(1);

    adj[2].push_back(3);
    adj[3].push_back(2);

    adj[3].push_back(4);
    adj[4].push_back(3);

    adj[4].push_back(1);
    adj[1].push_back(4);

    Solution obj;

    if(obj.isBipartite(V, adj)) {
        cout << "Graph is Bipartite" << endl;
    }
    else {
        cout << "Graph is NOT Bipartite" << endl;
    }

    return 0;
}

/*
Time Complexity: O(V + 2E) = O(V + E)

- Every vertex is visited once.
- Every adjacency list entry is traversed once.
- Therefore, TC = O(V + E).

Space Complexity: O(V)

- Color array: O(V).
- Recursive DFS stack: O(V) in the worst case.
- Therefore, Auxiliary SC = O(V).
*/
