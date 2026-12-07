#include <bits/stdc++.h>
using namespace std;

// Problem: Fibonacci Series
// Technique: DP (Tabulation)

int main() {
    int n = 7;

    vector<int> dp(n + 1, 0);

    // Base cases
    dp[0] = 0;
    if (n >= 1) {
        dp[1] = 1;
    }

    // Build the DP table from bottom to top
    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    // Print Fibonacci series
    cout << "Fibonacci Series: ";
    for (int i = 0; i <= n; i++) {
        cout << dp[i] << " ";
    }

    cout << endl;
    return 0;
}

// Time Complexity: O(N) - We calculate each Fibonacci number once.
// Space Complexity: O(N) - We use a DP vector of size N+1.




//OPTIMIZING SPACE TO O(1)
//   int main() {
//     int n = 7;

//     int prev2 = 0;
//     int prev = 1;

//     cout << "Fibonacci Series: ";

//     if (n >= 0) cout << prev2 << " ";
//     if (n >= 1) cout << prev << " ";

//     for (int i = 2; i <= n; i++) {
//         int curi = prev + prev2;

//         cout << curi << " ";

//         prev2 = prev;
//         prev = curi;
//     }
//     cout << endl;
//     return 0;
// }

// Time Complexity: O(N) - We calculate each Fibonacci number once.
// Space Complexity: O(1) - We use only three variables, regardless of N.