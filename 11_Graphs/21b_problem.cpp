
/*
Problem: Word Ladder II
LeetCode 126 / GFG
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<string>> findSequences(
        string beginWord,
        string endWord,
        vector<string>& wordList
    ) {

        unordered_set<string> st(
            wordList.begin(),
            wordList.end()
        );

        queue<vector<string>> q;

        // Queue stores complete paths
        q.push({beginWord});

        vector<string> usedOnLevel;
        usedOnLevel.push_back(beginWord);

        int level = 0;

        vector<vector<string>> ans;

        while (!q.empty()) {

            vector<string> vec = q.front();
            q.pop();

            // Remove words used in the previous level
            if (vec.size() > level) {

                level++;

                for (auto it : usedOnLevel) {
                    st.erase(it);
                }

                usedOnLevel.clear();
            }

            string word = vec.back();

            // Target reached
            if (word == endWord) {

                if (ans.empty()) {
                    ans.push_back(vec);
                }
                else if (ans[0].size() == vec.size()) {
                    ans.push_back(vec);
                }

                continue;
            }

            // Try changing each character
            for (int i = 0; i < word.size(); i++) {

                char original = word[i];

                for (char ch = 'a'; ch <= 'z'; ch++) {

                    word[i] = ch;

                    // Word exists in dictionary
                    if (st.count(word) > 0) {

                        vec.push_back(word);

                        q.push(vec);

                        // Mark visited at this level
                        usedOnLevel.push_back(word);

                        vec.pop_back();
                    }
                }

                // Restore original character
                word[i] = original;
            }
        }

        return ans;
    }
};

int main() {

    Solution obj;

    // Hardcoded sample input
    string beginWord = "hit";
    string endWord = "cog";

    vector<string> wordList = {
        "hot",
        "dot",
        "dog",
        "lot",
        "log",
        "cog"
    };

    vector<vector<string>> ans =
        obj.findSequences(beginWord, endWord, wordList);

    cout << "Shortest Transformation Sequences:\n";

    for (auto sequence : ans) {

        for (auto word : sequence) {
            cout << word << " ";
        }

        cout << endl;
    }

    return 0;
}

/*
Expected Output:
Shortest Transformation Sequences:
hit hot dot dog cog
hit hot lot log cog

Time Complexity:
Depends on the number of generated paths.
Each path stores/copies up to L words.
Word transformations require O(L * 26) checks per path.

Space Complexity:
Can be exponential in the number of words,
because the queue stores complete paths.

L = length of each word
*/
