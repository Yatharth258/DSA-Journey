
/*
Problem: Path With Minimum Effort (LeetCode 1631)

Time Complexity: O(N * M * log(N * M))
Space Complexity: O(N * M)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int MinimumEffort(vector<vector<int>>& heights) {

        int n = heights.size();
        int m = heights[0].size();

        // Min Heap: {effort, {row, col}}
        priority_queue<
            pair<int, pair<int, int>>,
            vector<pair<int, pair<int, int>>>,
            greater<pair<int, pair<int, int>>>
        > pq;

        vector<vector<int>> dist(n, vector<int>(m, 1e9));

        dist[0][0] = 0;

        pq.push({0, {0, 0}});

        int dr[] = {-1, 0, 1, 0};
        int dc[] = {0, 1, 0, -1};

        while (!pq.empty()) {

            auto it = pq.top();
            pq.pop();

            int diff = it.first;
            int row = it.second.first;
            int col = it.second.second;

            // Destination reached
            if (row == n - 1 && col == m - 1) {
                return diff;
            }

            for (int i = 0; i < 4; i++) {

                int newr = row + dr[i];
                int newc = col + dc[i];

                if (newr >= 0 && newc >= 0 &&
                    newr < n && newc < m) {
 
                    int heightDiff = abs(
                        heights[row][col] - heights[newr][newc]
                    );

                    int newEffort = max(heightDiff, diff);

                    if (newEffort < dist[newr][newc]) {

                        dist[newr][newc] = newEffort;

                        pq.push({newEffort, {newr, newc}});
                    }
                }
            }
        }

        return 0;
    }
};

int main() {

    vector<vector<int>> heights = {
        {1, 2, 2},
        {3, 8, 2},
        {5, 3, 5}
    };

    Solution obj;

    cout << "Minimum effort: "
         << obj.MinimumEffort(heights);

    return 0;
}

/*
Expected Output:
Minimum effort: 2
*/
