
/*
Problem: Word Ladder I
GFG / LeetCode 127
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int wordLadderLength(string startWord, string targetWord,
                         vector<string>& wordList) {

        // Step 1: Store all words in a set
        unordered_set<string> st(wordList.begin(), wordList.end());

        // If start and target are same
        if (startWord == targetWord) {
            return 1;
        }

        // Step 2: BFS queue
        queue<pair<string, int>> q;

        q.push({startWord, 1});

        // Mark starting word as visited
        st.erase(startWord);

        while (!q.empty()) {

            string word = q.front().first;
            int steps = q.front().second;

            q.pop();

            // Target reached
            if (word == targetWord) {
                return steps;
            }

            // Try changing every character
            for (int i = 0; i < word.size(); i++) {

                char original = word[i];

                for (char ch = 'a'; ch <= 'z'; ch++) {

                    word[i] = ch;

                    // Check whether transformed word exists
                    if (st.find(word) != st.end()) {

                        // Mark visited
                        st.erase(word);

                        // Push with one extra transformation
                        q.push({word, steps + 1});
                    }
                }

                // Restore original character
                word[i] = original;
            }
        }

        // Target cannot be reached
        return 0;
    }
};

int main() {

    Solution obj;

    // Hardcoded sample input
    string startWord = "hit";
    string targetWord = "cog";

    vector<string> wordList = {
        "hot",
        "dot",
        "dog",
        "lot",
        "log",
        "cog"
    };

    int ans = obj.wordLadderLength(
        startWord, targetWord, wordList
    );

    cout << "Word Ladder Length: " << ans << endl;

    return 0;
}

/*
Expected Output:
Word Ladder Length: 5

Transformation:
hit -> hot -> dot -> dog -> cog

Time Complexity: O(N * L * 26)
Space Complexity: O(N)

N = number of words in wordList
L = length of each word
*/
