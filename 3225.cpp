using namespace std;


#define ll long long
const int N = 100;
ll dp[N + 1][N + 1];
ll pre[N + 1];
ll pre2[N + 1][N + 1];
ll pre3[N + 1][N + 1];
ll col[N][N + 1];
class Solution {
   public:
    long long maximumScore(vector<vector<int>>& grid) {
        int n = grid.size();
        if (n == 1) {
            return 0;
        }
        for (int j = 0; j < n; j++) {
            for (int i = 0; i < n; i++) {
                col[j][i + 1] = col[j][i] + grid[i][j];
            }
        }
        for (int j = 0; j <= n; j++) {
            for (int k = 0; k <= n; k++) {
                if (j < k) {
                    dp[j][k] = col[0][k] - col[0][j];
                } else {
                    dp[j][k] = col[1][j] - col[1][k];
                }
            }
        }
        for (int i = 1; i < n - 1; i++) {
            for (int k = 0; k <= n; k++) {
                pre[k] = 0;
                for (int j = 0; j < k; j++) {
                    pre[k] = max(pre[k], dp[j][k]);
                }
                pre2[k][k] = dp[k][k];
                for (int j = k + 1; j <= n; j++) {
                    pre2[j][k] =
                        max(pre2[j - 1][k], dp[j][k] - col[i][j] + col[i][k]);
                }
                pre3[n][k] = dp[n][k];
                for (int j = n - 1; j >= k; j--) {
                    pre3[j][k] = max(pre3[j + 1][k], dp[j][k]);
                }
            }
            for (int j = 0; j <= n; j++) {
                for (int k = 0; k <= n; k++) {
                    if (j < k) {
                        dp[j][k] = max({pre[j] + col[i][k] - col[i][j],
                                        pre2[k][j] + col[i][k] - col[i][j],
                                        pre3[k][j]});
                    } else {
                        dp[j][k] = max(pre[j], pre3[j][j]) + col[i + 1][j] -
                                   col[i + 1][k];
                    }
                }
            }
        }
        ll res = 0;
        for (int j = 0; j <= n; j++) {
            for (int k = 0; k <= n; k++) {
                res = max(res, dp[j][k]);
            }
        }
        return res;
    }
};
