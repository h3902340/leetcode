using namespace std;


const int M = 1000;
int dp[2][M];
int pre1[M];
int pre2[M];

class Solution {
   public:
    int minimumDeleteSum(string s1, string s2) {
        int m = s1.size();
        int n = s2.size();
        pre1[0] = s1[0];
        pre2[0] = s2[0];
        for (int i = 1; i < m; i++) {
            pre1[i] = pre1[i - 1] + s1[i];
        }
        for (int j = 1; j < n; j++) {
            pre2[j] = pre2[j - 1] + s2[j];
        }
        bool p = 1;
        bool q = 0;
        for (int j = 0; j < n; j++) {
            for (int i = 0; i < m; i++) {
                if (s1[i] == s2[j]) {
                    if (i == 0) {
                        if (j == 0) {
                            dp[p][i] = 0;
                        } else {
                            dp[p][i] = pre2[j - 1];
                        }
                    } else {
                        if (j == 0) {
                            dp[p][i] = pre1[i - 1];
                        } else {
                            dp[p][i] = dp[q][i - 1];
                        }
                    }
                } else {
                    if (i == 0) {
                        dp[p][i] = pre2[j] + s1[i];
                    } else {
                        dp[p][i] = dp[p][i - 1] + s1[i];
                    }
                    if (j == 0) {
                        dp[p][i] = min(dp[p][i], pre1[i] + s2[j]);
                    } else {
                        dp[p][i] = min(dp[p][i], dp[q][i] + s2[j]);
                    }
                }
            }
            swap(p, q);
        }
        return dp[q][m - 1];
    }
};
