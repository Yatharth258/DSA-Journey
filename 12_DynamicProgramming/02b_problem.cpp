#include <bits/stdc++.h>
using namespace std;

int frogJump(int n, int k, vector<int>& heights) {

    if (n <= 1) return 0;

    vector<int> dp(n, INT_MAX);

    dp[0] = 0;

    for (int i = 1; i < n; i++) {

        for (int j = 1; j <= k; j++) {

            if (i - j >= 0) {

                int jump = dp[i - j] + abs(heights[i] - heights[i - j]);

                dp[i] = min(dp[i], jump);
            }
        }
    }

    return dp[n - 1];
}

int main() {

    int n = 5;
    int k = 3;

    vector<int> heights = {10, 20, 30, 10, 40};

    cout << "Minimum energy required: "
         << frogJump(n, k, heights) << endl;

    return 0;
}

// Time Complexity: O(N*K) - For every stone, we check up to K possible jumps.
// Space Complexity: O(N) - We use a DP array of size N.