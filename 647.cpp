#include <vector>


using namespace std;


// Manacher's algorithm can achieve O(m)
const int N = 1000;
bool dp[N][N];

class Solution {
   public:
    int countSubstrings(string s) {
        int n = s.size();
        int res = n;
        dp[0][0] = true;
        for (int i = 1; i < n; i++) {
            dp[i][i] = true;
            if (s[i - 1] == s[i]) {
                dp[i - 1][i] = true;
                res++;
            } else {
                dp[i - 1][i] = false;
            }
        }
        for (int l = 2; l < n; l++) {
            for (int i = 0; i + l < n; i++) {
                if (dp[i + 1][i + l - 1] && s[i] == s[i + l]) {
                    dp[i][i + l] = true;
                    res++;
                } else {
                    dp[i][i + l] = false;
                }
            }
        }
        return res;
    }
};
