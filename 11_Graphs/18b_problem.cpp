//Course Schedule II – Find Order of Courses (Topological Sort using BFS / Kahn's Algorithm)


#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    // Function to find the order of courses
    vector<int> findOrder(int V, int m, vector<vector<int>> prerequisites) {

        vector<int> adj[V];

        // Build adjacency list
        // prerequisite -> course
        for(auto it : prerequisites) {

            adj[it[1]].push_back(it[0]);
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

        // If all courses are completed, return ordering
        if(topo.size() == V) {
            return topo;
        }

        // Cycle exists, so no valid ordering
        return {};
    }
};

int main() {

    int V = 4;
    int m = 4;

    vector<vector<int>> prerequisites = {
        {1, 0},
        {2, 1},
        {3, 2},
        {2, 0}
    };

    Solution obj;

    vector<int> ans = obj.findOrder(V, m, prerequisites);

    if(ans.empty()) {
        cout << "No valid course ordering exists" << endl;
    }
    else {
        cout << "Course Order: ";

        for(auto course : ans) {
            cout << course << " ";
        }

        cout << endl;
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
