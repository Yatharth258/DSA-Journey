//Topological Sort Algorithm
//works only in directed acyclic graph


#include <bits/stdc++.h>
using namespace std;

class Solution {
private:

    void dfs(int node, vector<int>& vis, stack<int>& st,
             vector<int> adj[]) {

        vis[node] = 1;

        for(auto it : adj[node]) {

            if(!vis[it]) {
                dfs(it, vis, st, adj);
            }
        }

        // Push node after visiting all its adjacent nodes
        st.push(node);
    }

public:

    // Function to return vertices in Topological Order
    vector<int> topoSort(int V, vector<int> adj[]) {

        vector<int> vis(V, 0);

        stack<int> st;

        for(int i = 0; i < V; i++) {

            if(!vis[i]) {
                dfs(i, vis, st, adj);
            }
        }

        vector<int> ans;

        while(!st.empty()) {

            ans.push_back(st.top());
            st.pop();
        }

        return ans;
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

- Every vertex is visited once.
- Every directed edge is traversed once.
- Stack operations take O(1) per vertex.
- Therefore, TC = O(V + E).

Space Complexity: O(V)

- Visited array: O(V).
- Stack: O(V).
- Recursive DFS stack: O(V) in the worst case.
- Therefore, Auxiliary SC = O(V).
*/
