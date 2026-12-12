using namespace std;


const int M = 200;
const int N = 200;
const int K = 1000;
int dp[M][N][K + 1];
class Solution {
   public:
    int maxPathScore(vector<vector<int>>& grid, int k) {
        int m = grid.size();
        int n = grid[0].size();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                for (int l = 0; l <= k; l++) {
                    dp[i][j][l] = -1;
                }
            }
        }
        dp[0][0][0] = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                bool cost = grid[i][j] > 0;
                if (i > 0) {
                    for (int l = 0; l <= k - cost; l++) {
                        if (dp[i - 1][j][l] == -1) {
                            continue;
                        }
                        dp[i][j][l + cost] = max(dp[i][j][l + cost],
                                                 grid[i][j] + dp[i - 1][j][l]);
                    }
                }
                if (j > 0) {
                    for (int l = 0; l <= k - cost; l++) {
                        if (dp[i][j - 1][l] == -1) {
                            continue;
                        }
                        dp[i][j][l + cost] = max(dp[i][j][l + cost],
                                                 grid[i][j] + dp[i][j - 1][l]);
                    }
                }
            }
        }
        int res = -1;
        for (int l = k; l >= 0; l--) {
            res = max(res, dp[m - 1][n - 1][l]);
        }
        return res;
    }
};
