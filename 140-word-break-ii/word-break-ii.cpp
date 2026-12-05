#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    vector<string> wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> wordSet(wordDict.begin(), wordDict.end());
        unordered_map<int, vector<string>> memo;
        return dfs(0, s, wordSet, memo);
    }

private:
    vector<string> dfs(int start, const string& s,
                       const unordered_set<string>& wordSet,
                       unordered_map<int, vector<string>>& memo) {
        if (start == s.size()) {
            return {""};
        }
        if (memo.count(start)) {
            return memo[start];
        }

        vector<string> sentences;
        for (int end = start + 1; end <= s.size(); ++end) {
            string word = s.substr(start, end - start);
            if (wordSet.count(word)) {
                vector<string> suffixes = dfs(end, s, wordSet, memo);
                for (const string& suffix : suffixes) {
                    if (suffix.empty()) {
                        sentences.push_back(word);
                    } else {
                        sentences.push_back(word + " " + suffix);
                    }
                }
            }
        }

        return memo[start] = sentences;
    }
};
