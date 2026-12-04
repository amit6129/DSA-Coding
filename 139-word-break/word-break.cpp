#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    bool wordBreak(string s, vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());
        int n = static_cast<int>(s.size());

        // Find max word length to cap inner loop checks
        int maxLen = 0;
        for (const string& w : wordDict) {
            maxLen = max(maxLen, static_cast<int>(w.size()));
        }

        // dp[i] is true if prefix s[0..i-1] can be segmented
        vector<bool> dp(n + 1, false);
        dp[0] = true;

        for (int i = 1; i <= n; ++i) {
            int start = max(0, i - maxLen);
            for (int j = start; j < i; ++j) {
                if (dp[j] && dict.count(s.substr(j, i - j))) {
                    dp[i] = true;
                    break;
                }
            }
        }

        return dp[n];
    }
};
