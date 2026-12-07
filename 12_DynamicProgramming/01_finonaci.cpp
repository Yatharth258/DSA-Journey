
#include <bits/stdc++.h>
using namespace std;

// Problem: Fibonacci Series
// Technique: Recursion + DP (Memoization)

int fib(int n, vector<int>& dp) {

    // Base cases
    if (n <= 1) {
        return n;
    }

    // If already calculated, return stored answer
    if (dp[n] != -1) {
        return dp[n];
    }

    // Recursive calls + store the result
    return dp[n] = fib(n - 1, dp) + fib(n - 2, dp);
}

int main() {

    int n = 7;

    vector<int> dp(n + 1, -1);

    cout << "Fibonacci Series: ";

    for (int i = 0; i <= n; i++) {
        cout << fib(i, dp) << " ";
    }

    cout << endl;

    return 0;
}

// Time Complexity: O(N)
// Each Fibonacci state is calculated only once.

// Space Complexity: O(N) + O(N)
// O(N) for the DP array.
// O(N) for the recursion stack.
