#include <bits/stdc++.h>
using namespace std;

// Problem Statement:
// A ninja performs one of three activities each day.
// Each activity gives some points.
// The ninja cannot perform the same activity on two consecutive days.
// Find the maximum points the ninja can earn.

int f(int day, int last, vector<vector<int>> &points, vector<vector<int>> &dp) {

    if(day == 0) {
        int maxi = 0;

        for(int task = 0; task < 3; task++) {
            if(task != last) {
                maxi = max(maxi, points[0][task]);
            }
        }

        return maxi;
    }

    if(dp[day][last] != -1) return dp[day][last];

    int maxi = 0;

    for(int task = 0; task < 3; task++) {
        if(task != last) {
            int point = points[day][task] + f(day - 1, task, points, dp);

            maxi = max(maxi, point);
        }
    }

    return dp[day][last] = maxi;
}

int ninjaTraining(int n, vector<vector<int>> &points) {

    vector<vector<int>> dp(n, vector<int>(4, -1));

    return f(n - 1, 3, points, dp);
}

int main() {

    int n = 3;

    vector<vector<int>> points = {
        {10, 40, 70},
        {20, 50, 80},
        {30, 60, 90}
    };

    cout << ninjaTraining(n, points) << endl;

    return 0;
}

/*
Time Complexity: O(N * 4 * 3) = O(N)
- There are N * 4 possible DP states.
- Each state checks at most 3 tasks.

Space Complexity: O(N * 4) + O(N) = O(N)
- O(N * 4) for the DP array.
- O(N) for the recursion stack.
*/