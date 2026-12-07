using namespace std;


const int N = 5e4;
const int K = 50;
const int MOD = 1e9 + 7;
int dp[2][N][K];
int add(int a, int b) {
    a += b;
    if (a >= MOD) {
        a -= MOD;
    }
    return a;
}

class Solution {
   public:
    int numberOfPaths(vector<vector<int>>& grid, int k) {
        int m = grid.size();
        int n = grid[0].size();
        int a = 0;
        if (n == 1) {
            for (int i = 0; i < m; i++) {
                a = (a + grid[i][0]) % k;
            }
            if (a == 0) {
                return 1;
            }
            return 0;
        }
        for (int j = 0; j < n; j++) {
            for (int l = 0; l < k; l++) {
                dp[0][j][l] = 0;
            }
            a = (a + grid[0][j]) % k;
            dp[0][j][a] = 1;
        }
        bool p = false;
        a = grid[0][0];
        for (int i = 1; i < m; i++) {
            p = !p;
            a = (a + grid[i][0]) % k;
            int r = grid[i][1] % k;
            for (int l = 0; l < k; l++) {
                dp[p][1][r] = dp[!p][1][l];
                r++;
                if (r >= k) {
                    r -= k;
                }
            }
            dp[p][1][(a + grid[i][1]) % k]++;
            for (int j = 2; j < n; j++) {
                int r = grid[i][j] % k;
                for (int l = 0; l < k; l++) {
                    dp[p][j][r] = add(dp[p][j - 1][l], dp[!p][j][l]);
                    r++;
                    if (r >= k) {
                        r -= k;
                    }
                }
            }
        }
        return dp[p][n - 1][0];
    }
};
