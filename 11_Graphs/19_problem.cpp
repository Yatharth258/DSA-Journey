//Alien Dictionary


/*
Problem: Alien Dictionary (GFG)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    // Topological Sort using BFS (Kahn's Algorithm)
    // Works for multiple connected components.
    vector<int> topoSort(int V, vector<int> adj[]) {

        vector<int> indegree(V, 0);

        // Calculate indegree of every node
        for (int i = 0; i < V; i++) {
            for (auto it : adj[i]) {
                indegree[it]++;
            }
        }

        queue<int> q;

        // Push nodes having indegree 0
        for (int i = 0; i < V; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> topo;

        while (!q.empty()) {
            int node = q.front();
            q.pop();

            topo.push_back(node);

            // Remove this node from the graph
            for (auto it : adj[node]) {
                indegree[it]--;

                if (indegree[it] == 0) {
                    q.push(it);
                }
            }
        }

        return topo;
    }

public:
    string findOrder(string dict[], int N, int K) {

        vector<int> adj[K];

        // Build graph by comparing adjacent words
        for (int i = 0; i < N - 1; i++) {

            string s1 = dict[i];
            string s2 = dict[i + 1];

            int len = min(s1.size(), s2.size());

            for (int ptr = 0; ptr < len; ptr++) {

                if (s1[ptr] != s2[ptr]) {

                    adj[s1[ptr] - 'a'].push_back(
                        s2[ptr] - 'a'
                    );

                    // First differing character decides
                    break;
                }
            }
        }

        vector<int> topo = topoSort(K, adj);

        string ans = "";

        for (auto it : topo) {
            ans += char(it + 'a');
        }

        return ans;
    }
};

int main() {

    Solution obj;

    // Hardcoded sample input
    int N = 5;
    int K = 4;

    string dict[] = {
        "baa",
        "abcd",
        "abca",
        "cab",
        "cad"
    };

    string ans = obj.findOrder(dict, N, K);

    cout << "Alien Dictionary Order: " << ans << endl;

    return 0;
}

/*
Expected Output:
Alien Dictionary Order: bdac

Time Complexity: O(N * L + K + E)
Space Complexity: O(K + E)

N = number of words
L = maximum length of a word
K = number of characters
E = number of edges in the graph
*/


//#Extra: two checks when dictinary is not possible
//1. Cycle in the graph
// If the character ordering creates a cycle, no valid alphabet order exists.
// dict = {"a", "b", "a"}

// 2. Invalid prefix ordering
// If the first word is longer than the second word, and the second word is its prefix, the dictionary is invalid.
// dict = {"abcd", "abc"}