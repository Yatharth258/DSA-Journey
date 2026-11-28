
/*
Problem: Minimum Multiplications to Reach End (GFG)
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumMultiplications(vector<int>& arr, int start, int end) {

        queue<pair<int, int>> q;

        q.push({start, 0});

        vector<int> dist(100000, 1e9);

        dist[start] = 0;

        int mod = 100000;

        if (start == end) return 0;

        while (!q.empty()) {

            int node = q.front().first;
            int steps = q.front().second;

            q.pop();

            for (auto it : arr) {

                int num = (it * node) % mod;

                if (steps + 1 < dist[num]) {

                    dist[num] = steps + 1;

                    if (num == end) {
                        return steps + 1;
                    }

                    q.push({num, steps + 1});
                }
            }
        }

        return -1;
    }
};

int main() {

    vector<int> arr = {2, 5, 7};

    int start = 3;
    int end = 30;

    Solution obj;

    cout << "Minimum multiplications: "
         << obj.minimumMultiplications(arr, start, end);

    return 0;
}

/*
Expected Output:
Minimum multiplications: 2

Time Complexity: O(100000 * arr.size())
There are at most 100000 possible states.
For each state, we try every multiplier in arr.

Space Complexity: O(100000)
The distance array and queue can store up to
100000 possible states.
*/
