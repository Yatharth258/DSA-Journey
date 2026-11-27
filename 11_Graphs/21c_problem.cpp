//CP way of word ladder II


/*
Problem: Word Ladder II
LeetCode 126 - All Shortest Transformation Sequences
*/

#include <bits/stdc++.h>
using namespace std;

class Solution {
private:
    unordered_map<string, int> mpp;
    vector<vector<string>> ans;
    string b;
    int sz;

    // DFS: Reconstruct shortest paths backwards
    void dfs(string word, vector<string>& seq) {

        // Reached beginWord
        if (word == b) {

            // Reverse a COPY, not the original sequence
            vector<string> path = seq;

            reverse(path.begin(), path.end());

            ans.push_back(path);
            return;
        }

        int steps = mpp[word];

        // Try changing every character
        for (int i = 0; i < sz; i++) {

            char original = word[i];

            for (char ch = 'a'; ch <= 'z'; ch++) {

                word[i] = ch;

                // Move to a word whose distance is one less
                if (mpp.find(word) != mpp.end() &&
                    mpp[word] + 1 == steps) {

                    seq.push_back(word);

                    dfs(word, seq);

                    seq.pop_back();
                }
            }

            // Restore original character
            word[i] = original;
        }
    }

public:
    vector<vector<string>> findLadders(
        string beginWord,
        string endWord,
        vector<string>& wordList
    ) {

        // Reset data members
        mpp.clear();
        ans.clear();

        unordered_set<string> st(
            wordList.begin(),
            wordList.end()
        );

        queue<string> q;

        b = beginWord;
        sz = beginWord.size();

        q.push(beginWord);
        mpp[beginWord] = 1;

        st.erase(beginWord);

        // ---------------- BFS ----------------
        while (!q.empty()) {

            string word = q.front();
            q.pop();

            int steps = mpp[word];

            // Shortest distance to endWord is found
            if (word == endWord) {
                break;
            }

            for (int i = 0; i < sz; i++) {

                char original = word[i];

                for (char ch = 'a'; ch <= 'z'; ch++) {

                    word[i] = ch;

                    if (st.count(word)) {

                        q.push(word);

                        st.erase(word);

                        mpp[word] = steps + 1;
                    }
                }

                word[i] = original;
            }
        }

        // ---------------- DFS ----------------
        if (mpp.find(endWord) != mpp.end()) {

            vector<string> seq;

            // Start from endWord and move backwards
            seq.push_back(endWord);

            dfs(endWord, seq);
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
        obj.findLadders(beginWord, endWord, wordList);

    cout << "All Shortest Transformation Sequences:\n";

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
All Shortest Transformation Sequences:
hit hot dot dog cog
hit hot lot log cog

Time Complexity:
BFS: O(N * L * 26), approximately
DFS: Output-dependent, as it explores all shortest paths

Space Complexity:
O(N * L) for storing words, distances, and queue
Additional space for all returned sequences

N = number of words
L = length of each word
*/
