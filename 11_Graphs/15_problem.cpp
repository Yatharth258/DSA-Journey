//Detect a cycle in an undirected graph using DFS



#include <bits/stdc++.h>
using namespace std;

class Solution {
private:

    bool dfsCheck(int node, vector<int> adj[],
                  vector<int>& vis, vector<int>& pathVis) {

        vis[node] = 1;
        pathVis[node] = 1;

        // Traverse all adjacent nodes
        for(auto it : adj[node]) {

            // If the adjacent node is not visited
            if(!vis[it]) {

                if(dfsCheck(it, adj, vis, pathVis) == true) {
                    return true;
                }
            }

            // If the node is already visited in the same DFS path
            else if(pathVis[it]) {

                return true;
            }
        }

        // Remove the node from the current DFS path
        pathVis[node] = 0;

        return false;
    }

public:

    // Function to detect cycle in a directed graph
    bool isCyclic(int V, vector<int> adj[]) {

        vector<int> vis(V, 0);
        vector<int> pathVis(V, 0);

        for(int i = 0; i < V; i++) {

            if(!vis[i]) {

                if(dfsCheck(i, adj, vis, pathVis) == true) {
                    return true;
                }
            }
        }

        return false;
    }
};

int main() {

    int V = 5;

    vector<int> adj[V];

    // Directed edges
    adj[0].push_back(1);
    adj[1].push_back(2);
    adj[2].push_back(3);
    adj[3].push_back(4);

    // Back edge forming a cycle
    adj[4].push_back(2);

    Solution obj;

    if(obj.isCyclic(V, adj)) {
        cout << "Cycle detected" << endl;
    }
    else {
        cout << "No cycle detected" << endl;
    }

    return 0;
}

/*
Time Complexity: O(V + E)

- Every vertex is visited once.
- Every directed edge is traversed once.
- Therefore, TC = O(V + E).

Space Complexity: O(V)

- Visited array: O(V).
- Path visited array: O(V).
- Recursive DFS stack: O(V) in the worst case.
- Therefore, Auxiliary SC = O(V).
*/
