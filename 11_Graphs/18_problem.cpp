//Course Schedule – I (Prerequisite Tasks) using BFS (Kahn's Algorithm)

// There are a total of N tasks, labeled from 0 to N-1. Some tasks may have
// prerequisites, for example to do task 0 you have to first complete task 1,
// which is expressed as a pair: [0, 1]
// Given the total number of tasks N and a list of prerequisite pairs P, find if
// it is possible to finish all tasks.



#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    // Function to check whether all courses can be completed
    bool isPossible(int V, vector<pair<int, int>>& prerequisites) {

        vector<int> adj[V];

        // Build adjacency list
        for(auto it : prerequisites) {

            adj[it.first].push_back(it.second);
        }

        vector<int> indegree(V, 0);

        // Calculate indegree of every node
        for(int i = 0; i < V; i++) {

            for(auto it : adj[i]) {
                indegree[it]++;
            }
        }

        queue<int> q;

        // Push nodes having indegree 0
        for(int i = 0; i < V; i++) {

            if(indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> topo;

        // Kahn's Algorithm
        while(!q.empty()) {

            int node = q.front();
            q.pop();

            topo.push_back(node);

            // Remove outgoing edges
            for(auto it : adj[node]) {

                indegree[it]--;

                if(indegree[it] == 0) {
                    q.push(it);
                }
            }
        }

        // If all nodes are processed, all courses are possible
        if(topo.size() == V) {
            return true;
        }

        return false;
    }
};

int main() {

    int V = 4;

    vector<pair<int, int>> prerequisites = {
        {1, 0},
        {2, 1},
        {3, 2}
    };

    Solution obj;

    if(obj.isPossible(V, prerequisites)) {
        cout << "All courses can be completed" << endl;
    }
    else {
        cout << "All courses cannot be completed" << endl;
    }

    return 0;
}

/*
Time Complexity: O(V + E)

- Building adjacency list: O(E).
- Calculating indegree: O(V + E).
- BFS traversal: O(V + E).
- Therefore, TC = O(V + E).

Space Complexity: O(V + E)

- Adjacency list: O(V + E).
- Indegree array: O(V).
- Queue: O(V).
- Topological sort vector: O(V).
- Therefore, SC = O(V + E).
*/
