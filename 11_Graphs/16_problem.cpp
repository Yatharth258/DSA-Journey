//Find Eventual Safe States - DFS
// A directed graph of V vertices and E edges is given in the form of an
// adjacency list adj. Each node of the graph is labelled with a distinct
// integer in the range 0 to V - 1
// A node is a terminal node if there are no outgoing edges. A node is a
// safe node if every possible path starting from that node leads to a
// terminal node.
// You have to return an array containing all the safe nodes of the graph.
// The answer should be sorted in ascending order.



#include <bits/stdc++.h>
using namespace std;

class Solution {
private:

    bool dfsCheck(int node, vector<int> adj[],
                  vector<int>& vis, vector<int>& pathVis,
                  vector<int>& check) {

        vis[node] = 1;
        pathVis[node] = 1;
        check[node] = 0;

        // Traverse all adjacent nodes
        for(auto it : adj[node]) {

            // If adjacent node is not visited
            if(!vis[it]) {

                if(dfsCheck(it, adj, vis, pathVis, check) == true) {

                    check[node] = 0;
                    return true;
                }
            }

            // If node is already present in current DFS path
            else if(pathVis[it]) {

                check[node] = 0;
                return true;
            }
        }

        // If no cycle is found, this node is safe
        check[node] = 1;

        // Remove node from current DFS path
        pathVis[node] = 0;

        return false;
    }

public:

    // Function to find eventual safe nodes
    vector<int> eventualSafeNodes(int V, vector<int> adj[]) {

        vector<int> vis(V, 0);
        vector<int> pathVis(V, 0);
        vector<int> check(V, 0);

        vector<int> safeNodes;

        for(int i = 0; i < V; i++) {

            if(!vis[i]) {

                dfsCheck(i, adj, vis, pathVis, check);
            }
        }

        // Collect all safe nodes in sorted order
        for(int i = 0; i < V; i++) {

            if(check[i] == 1) {
                safeNodes.push_back(i);
            }
        }

        return safeNodes;
    }
};

int main() {

    int V = 7;

    vector<int> adj[V];

    // Directed edges
    adj[0].push_back(1);
    adj[0].push_back(2);

    adj[1].push_back(2);

    adj[2].push_back(3);

    adj[3].push_back(4);

    adj[4].push_back(5);

    adj[5].push_back(3);

    adj[6].push_back(5);

    Solution obj;

    vector<int> ans = obj.eventualSafeNodes(V, adj);

    cout << "Eventual Safe Nodes: ";

    for(auto node : ans) {
        cout << node << " ";
    }

    cout << endl;

    return 0;
}

/*
Time Complexity: O(V + E)

- Every vertex is visited once.
- Every directed edge is traversed once.
- Collecting safe nodes takes O(V).
- Therefore, TC = O(V + E).

Space Complexity: O(V)

- Visited array: O(V).
- Path visited array: O(V).
- Check array: O(V).
- Recursive DFS stack: O(V) in the worst case.
- Therefore, Auxiliary SC = O(V).
*/
