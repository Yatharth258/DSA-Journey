//Find Eventual Safe States – BFS (Kahn's Algorithm using Reverse Graph)


#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
 
    // Question: Find Eventual Safe Nodes using BFS (Kahn's Algorithm)

    vector<int> eventualSafeNodes(int V, vector<int> adj[]) {

        vector<int> adjRev[V];

        vector<int> indegree(V, 0);

        // Reverse the graph
        for(int i = 0; i < V; i++) {

            for(auto it : adj[i]) {

                adjRev[it].push_back(i);
                indegree[i]++;
            }
        }

        queue<int> q;

        vector<int> safeNodes;

        // Push nodes having indegree 0 in reversed graph
        for(int i = 0; i < V; i++) {

            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        // BFS traversal
        while(!q.empty()) {

            int node = q.front();
            q.pop();

            safeNodes.push_back(node);

            for(auto it : adjRev[node]) {

                indegree[it]--;

                if(indegree[it] == 0) {
                    q.push(it);
                }
            }
        }

        sort(safeNodes.begin(), safeNodes.end());

        return safeNodes;
    }
};

int main() {

    int V = 7;

    vector<int> adj[V];

    // Directed edges
    adj[0].push_back(1);

    adj[1].push_back(2);

    adj[2].push_back(1);
    adj[2].push_back(5);

    adj[3].push_back(0);
    adj[3].push_back(4);

    adj[4].push_back(5);

    adj[6].push_back(4);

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
Time Complexity: O(V + E + V log V)

- Reverse graph: O(V + E).
- BFS traversal: O(V + E).
- Sorting: O(V log V).

Space Complexity: O(V + E)

- Reverse adjacency list: O(V + E).
- Indegree array: O(V).
- Queue: O(V).
- Safe nodes vector: O(V).
*/
