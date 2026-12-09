#include <bits/stdc++.h>
using namespace std;

// Problem Statement:
// Given an array of integers, find the maximum sum of elements
// such that no two selected elements are adjacent.

int maximumNonAdjacentSum(vector<int> &nums) {
    int n = nums.size();

    int prev = nums[0];
    int prev2 = 0;

    for(int i = 1; i < n; i++) {
        int take = nums[i];

        if(i > 1) take += prev2;

        int notTake = 0 + prev;

        int curi = max(take, notTake);

        prev2 = prev;
        prev = curi;
    }

    return prev;
}

int main() {
    vector<int> nums = {2, 1, 4, 9};

    cout << maximumNonAdjacentSum(nums) << endl;

    return 0;
}

/*
Time Complexity: O(N)
- We traverse the array only once.

Space Complexity: O(1)
- We use only three variables: prev, prev2 and curi.
- No extra DP array is used.
*/