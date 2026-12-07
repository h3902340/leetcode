using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
const int M = 15;
const int N = 15;
ll dp[2][M][2];
class Solution {
   public:
    int maxProductPath(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        dp[0][0][0] = grid[0][0];
        dp[1][0][0] = grid[0][0];
        for (int i = 1; i < m; i++) {
            dp[0][i][0] = dp[0][i - 1][0] * grid[i][0];
            dp[1][i][0] = dp[0][i][0];
        }
        int p = 0;
        int q = 1;
        for (int j = 1; j < n; j++) {
            dp[0][0][q] = dp[0][0][p] * grid[0][j];
            dp[1][0][q] = dp[0][0][q];
            for (int i = 1; i < m; i++) {
                dp[0][i][q] = grid[i][j];
                dp[1][i][q] = grid[i][j];
                if (grid[i][j] > 0) {
                    dp[0][i][q] *= min(dp[0][i - 1][q], dp[0][i][p]);
                    dp[1][i][q] *= max(dp[1][i - 1][q], dp[1][i][p]);
                } else {
                    dp[0][i][q] *= max(dp[1][i - 1][q], dp[1][i][p]);
                    dp[1][i][q] *= min(dp[0][i - 1][q], dp[0][i][p]);
                }
            }
            swap(p, q);
        }
        ll res = max(dp[0][m - 1][p], dp[1][m - 1][p]);
        if (res < 0) {
            return -1;
        }
        return res % MOD;
    }
};
