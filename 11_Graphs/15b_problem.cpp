//Detect of cycle in an directed graph using BFS (kahns algorithm)
//before this solution watch 17b_problem.cpp


#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    // Function to detect cycle in a directed graph
    bool isCyclic(int V, vector<int> adj[]) {

        vector<int> indegree(V, 0);

        // Calculate indegree of every node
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

        int cnt = 0;

        // BFS traversal (Kahn's Algorithm)
        while(!q.empty()) {

            int node = q.front();
            q.pop();

            cnt++;

            // Remove outgoing edges by reducing indegree
            for(auto it : adj[node]) {

                indegree[it]--;

                if(indegree[it] == 0) {
                    q.push(it);
                }
            }
        }

        // If all nodes are processed, no cycle exists
        if(cnt == V) {
            return false;
        }

        return true;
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

- Calculating indegree: O(V + E).
- Every node enters and leaves the queue at most once.
- Every edge is processed once.
- Therefore, TC = O(V + E).

Space Complexity: O(V)

- Indegree array: O(V).
- Queue: O(V) in the worst case.
- Therefore, Auxiliary SC = O(V).
*/
