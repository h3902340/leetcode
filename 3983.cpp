#include <string>
#include <vector>
using namespace std;

class Solution {
   public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();
        vector<int> dp(n, m);
        int i = 0;
        for (int j = 0; j < m; j++) {
            if (s[i] == t[j]) {
                dp[i] = j;
                i++;
                if (i == n) return true;
            }
        }
        i = n - 1;
        for (int j = m - 1; j >= 0; j--) {
            if (s[i] == t[j]) {
                dp[i] = j;
                i--;
            } else {
                if (i == 0) return true;
                if (dp[i - 1] < j) {
                    return true;
                }
            }
        }
        return false;
    }
};
