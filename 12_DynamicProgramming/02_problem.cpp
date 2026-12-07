#include <bits/stdc++.h>
using namespace std;

int frogJump(int n, vector<int>& heights) {

    if (n <= 1) return 0;

    int prev = 0;
    int prev2 = 0;

    for (int i = 1; i < n; i++) {

        int fs = prev + abs(heights[i] - heights[i - 1]);

        int ss = INT_MAX;

        if (i > 1) {
            ss = prev2 + abs(heights[i] - heights[i - 2]);
        }

        int curi = min(fs, ss);

        prev2 = prev;
        prev = curi;
    }

    return prev;
}

int main() {
    int n = 4;
    vector<int> heights = {10, 20, 30, 10};

    cout << "Minimum energy required: " << frogJump(n, heights) << endl;

    return 0;
}

// Time Complexity: O(N) - Each stone is processed once.
// Space Complexity: O(1) - Only three variables are used; no DP array.