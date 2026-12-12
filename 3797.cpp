#include <cmath>


using namespace std;


const int MOD = 1e9 + 7;
const int M = 750;
int dp[2][M];
int add(int a, int b) {
    a += b;
    if (a >= MOD) {
        a -= MOD;
    }
    return a;
}
int sub(int a, int b) {
    a -= b;
    if (a < 0) {
        a += MOD;
    }
    return a;
}
class Solution {
   public:
    int numberOfRoutes(vector<string>& grid, int d) {
        int n = grid.size();
        int m = grid[0].size();
        int a = d - 1;
        for (int j = 0; j < m; j++) {
            if (grid[0][j] == '#') {
                dp[0][j] = 0;
            } else {
                dp[0][j] = 1;
            }
            if (j > 0) {
                dp[0][j] += dp[0][j - 1];
            }
        }
        bool p = 1;
        bool q = 0;
        for (int j = 0; j < m; j++) {
            if (grid[0][j] == '#') {
                dp[p][j] = 0;
            } else {
                int l = max(j - d, 0);
                int r = min(j + d, m - 1);
                dp[p][j] = dp[q][r];
                if (l > 0) {
                    dp[p][j] -= dp[q][l - 1];
                }
            }
            if (j > 0) {
                dp[p][j] += dp[p][j - 1];
            }
        }
        swap(p, q);
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == '#') {
                    dp[p][j] = 0;
                } else {
                    int l = max(j - a, 0);
                    int r = min(j + a, m - 1);
                    dp[p][j] = dp[q][r];
                    if (l > 0) {
                        dp[p][j] = sub(dp[p][j], dp[q][l - 1]);
                    }
                }
                if (j > 0) {
                    dp[p][j] = add(dp[p][j], dp[p][j - 1]);
                }
            }
            swap(p, q);
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == '#') {
                    dp[p][j] = 0;
                } else {
                    int l = max(j - d, 0);
                    int r = min(j + d, m - 1);
                    dp[p][j] = dp[q][r];
                    if (l > 0) {
                        dp[p][j] = sub(dp[p][j], dp[q][l - 1]);
                    }
                }
                if (j > 0) {
                    dp[p][j] = add(dp[p][j], dp[p][j - 1]);
                }
            }
            swap(p, q);
        }
        return dp[q][m - 1];
    }
};
