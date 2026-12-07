
#include <bits/stdc++.h>
using namespace std;

// Problem: Accounts Merge (LeetCode 721)
// Technique: DSU - Union by Size + Path Compression

class DisjointSet {
public:
    vector<int> size, parent;

    DisjointSet(int n) {
        size.resize(n, 1);
        parent.resize(n);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }
    }

    int findUPar(int node) {
        if (node == parent[node]) {
            return node;
        }

        return parent[node] = findUPar(parent[node]);
    }

    void unionBySize(int u, int v) {
        int ulp_u = findUPar(u);
        int ulp_v = findUPar(v);

        if (ulp_u == ulp_v) {
            return;
        }

        if (size[ulp_u] < size[ulp_v]) {
            parent[ulp_u] = ulp_v;
            size[ulp_v] += size[ulp_u];
        }
        else {
            parent[ulp_v] = ulp_u;
            size[ulp_u] += size[ulp_v];
        }
    }
};

class Solution {
public:
    vector<vector<string>> accountsMerge(
        vector<vector<string>>& accounts
    ) {

        int n = accounts.size();

        DisjointSet ds(n);

        unordered_map<string, int> mapMailNode;

        // Step 1: Connect accounts having common emails
        for (int i = 0; i < n; i++) {

            for (int j = 1; j < accounts[i].size(); j++) {

                string mail = accounts[i][j];

                if (mapMailNode.find(mail) == mapMailNode.end()) {
                    mapMailNode[mail] = i;
                }
                else {
                    ds.unionBySize(i, mapMailNode[mail]);
                }
            }
        }

        // Step 2: Group emails according to ultimate parent
        vector<vector<string>> mergedMail(n);

        for (auto it : mapMailNode) {

            string mail = it.first;
            int node = ds.findUPar(it.second);

            mergedMail[node].push_back(mail);
        }

        // Step 3: Sort emails and construct final answer
        vector<vector<string>> ans;

        for (int i = 0; i < n; i++) {

            if (mergedMail[i].empty()) {
                continue;
            }

            sort(mergedMail[i].begin(), mergedMail[i].end());

            vector<string> temp;

            temp.push_back(accounts[i][0]);

            for (auto mail : mergedMail[i]) {
                temp.push_back(mail);
            }

            ans.push_back(temp);
        }

        // Optional: Sort accounts for deterministic output
        sort(ans.begin(), ans.end());

        return ans;
    }
};

int main() {

    vector<vector<string>> accounts = {
        {"John", "johnsmith@mail.com", "john_newyork@mail.com"},
        {"John",  "john00@mail.com" , "johnsmith@mail.com"},
        {"Mary", "mary@mail.com"},
        {"John", "johnnybravo@mail.com"}
    };

    Solution obj;

    vector<vector<string>> ans = obj.accountsMerge(accounts);

    for (auto account : ans) {
        for (auto value : account) {
            cout << value << " ";
        }
        cout << endl;
    }

    return 0;
}

// Time Complexity: O(M log M + N * α(N)) approximately
// M = Total number of email entries.
// N = Number of accounts.
// Sorting the emails dominates the complexity.

// Space Complexity: O(N + M)
// DSU stores N accounts, while the map and mergedMail
// store up to M unique emails.
