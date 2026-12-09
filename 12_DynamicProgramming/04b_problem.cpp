#include <bits/stdc++.h>
using namespace std;

// Problem Statement:
// A ninja performs one of three activities each day.
// Each activity gives some points.
// The ninja cannot perform the same activity on two consecutive days.
// Find the maximum points the ninja can earn.

int ninjaTraining(int n, vector<vector<int>> &points) {

    vector<vector<int>> dp(n, vector<int>(4, 0));

    // Base Case: Day 0
    for(int last = 0; last < 4; last++) {
        int maxi = 0;

        for(int task = 0; task < 3; task++) {
            if(task != last) {
                maxi = max(maxi, points[0][task]);
            }
        }

        dp[0][last] = maxi;
    }

    // Remaining Days
    for(int day = 1; day < n; day++) {

        for(int last = 0; last < 4; last++) {

            int maxi = 0;

            for(int task = 0; task < 3; task++) {

                if(task != last) {

                    int point = points[day][task] + dp[day - 1][task]; 

                    maxi = max(maxi, point);
                }
            }

            dp[day][last] = maxi;
        }
    }

    return dp[n - 1][3];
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
- Outer loop runs N-1 times.
- Second loop runs 4 times.
- Third loop runs 3 times.

Space Complexity: O(N * 4) = O(N)
- We use a 2D DP array of size N * 4.
*/

//Space Optimization
// int ninjaTraining(int n, vector<vector<int>> &points) {

//     vector<int> prev(4, 0);

//     for(int last = 0; last < 4; last++) {
//         for(int task = 0; task < 3; task++) {
//             if(task != last) {
//                 prev[last] = max(prev[last], points[0][task]);
//             }
//         }
//     }

//     for(int day = 1; day < n; day++) {

//         vector<int> cur(4, 0);

//         for(int last = 0; last < 4; last++) {
//             for(int task = 0; task < 3; task++) {

//                 if(task != last) {
//                     int point = points[day][task] + prev[task];
//                     cur[last] = max(cur[last], point);
//                 }
//             }
//         }

//         prev = cur;
//     }

//     return prev[3];
// }

/*
Time Complexity: O(N * 4 * 3) = O(N)

Space Complexity: O(4) + O(4) = O(1)
- Two arrays of size 4: prev and cur.
*/