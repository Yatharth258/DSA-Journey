//Topological Sort of a Directed Acyclic Graph (DAG) – BFS Approach (Kahn's Algorithm)
//only for Directed Acyclic Graph
//based on BFS algorithm



#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    // Function to return vertices in Topological Order
    vector<int> topoSort(int V, vector<int> adj[]) {

        vector<int> indegree(V, 0);

        // Calculate indegree of every vertex
        for(int i = 0; i < V; i++) {

            for(auto it : adj[i]) {
                indegree[it]++;
            }
        }

        queue<int> q;

        // Push all nodes having indegree 0
        for(int i = 0; i < V; i++) {

            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> topo;

        // BFS traversal
        while(!q.empty()) {

            int node = q.front();
            q.pop();

            topo.push_back(node);

            // Remove the outgoing edges of this node
            for(auto it : adj[node]) {

                indegree[it]--;

                if(indegree[it] == 0) {
                    q.push(it);
                }
            }
        }

        return topo;
    }
};

int main() {

    int V = 6;

    vector<int> adj[V];

    // Directed edges
    adj[5].push_back(2);
    adj[5].push_back(0);

    adj[4].push_back(0);
    adj[4].push_back(1);

    adj[2].push_back(3);
    adj[3].push_back(1);

    Solution obj;

    vector<int> ans = obj.topoSort(V, adj);

    cout << "Topological Sort: ";

    for(auto node : ans) {
        cout << node << " ";
    }

    cout << endl;

    return 0;
}

/*
Time Complexity: O(V + E)

- Calculating indegree: O(V + E).
- Every vertex enters and leaves the queue at most once.
- Every directed edge is processed once.
- Therefore, TC = O(V + E).

Space Complexity: O(V)

- Indegree array: O(V).
- Queue: O(V).
- Topological sort vector: O(V).
- Therefore, Auxiliary SC = O(V).
*/

