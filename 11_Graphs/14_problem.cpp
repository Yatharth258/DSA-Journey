//Bipartite graph : a graph which can be represented in two colors such that no two consecutive colrs are same 
//-> A linear graph is always Bipartite
//-> A cyclic graph with cycle having even length is also Bipartite
//-> A cyclic graph with cycle having odd length is not Bipartite



#include <bits/stdc++.h>
using namespace std;

class Solution {
private:

    // Function to check whether a component is bipartite
    bool check(int start, int V, vector<int> adj[], vector<int>& color) {

        queue<int> q;
        q.push(start);

        color[start] = 0;

        while(!q.empty()) {

            int node = q.front();
            q.pop();

            for(auto it : adj[node]) {

                // If adjacent node is not colored
                // Give it the opposite color
                if(color[it] == -1) {

                    color[it] = !color[node];
                    q.push(it);
                }

                // If adjacent node has the same color
                // Graph is not bipartite
                else if(color[it] == color[node]) {

                    return false;
                }
            }
        }

        return true;
    }

public:

    // Function to check whether a graph is bipartite
    bool isBipartite(int V, vector<int> adj[]) {

        vector<int> color(V, -1);

        // Check all components of the graph
        for(int i = 0; i < V; i++) {

            if(color[i] == -1) {

                if(check(i, V, adj, color) == false) {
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

    // Adding edge to form a cycle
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
- BFS queue: O(V) in the worst case.
- Therefore, Auxiliary SC = O(V).
*/
