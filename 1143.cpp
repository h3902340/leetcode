#include <vector>


using namespace std;


const int NMAX = 1000;
int dp[NMAX][NMAX];

class Solution {
   public:
    int longestCommonSubsequence(string text1, string text2) {
        int n = text1.size();
        int m = text2.size();
        bool has = false;
        for (int i = 0; i < n; i++) {
            has |= text1[i] == text2[0];
            dp[i][0] = has;
        }
        has = false;
        for (int j = 0; j < m; j++) {
            has |= text1[0] == text2[j];
            dp[0][j] = has;
        }
        for (int i = 1; i < n; i++) {
            for (int j = 1; j < m; j++) {
                if (text1[i] == text2[j]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                } else {
                    dp[i][j] = max(dp[i][j - 1], dp[i - 1][j]);
                }
            }
        }
        return dp[n - 1][m - 1];
    }
};
