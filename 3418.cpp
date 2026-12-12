using namespace std;


const int M = 500;
const int N = 500;
int dp[2][N][3];
class Solution {
   public:
    int maximumAmount(vector<vector<int>>& coins) {
        int m = coins.size();
        int n = coins[0].size();
        int p = 0;
        int q = 1;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                for (int k = 0; k < 3; k++) {
                    dp[q][j][k] = INT32_MIN;
                    for (int l = 0; l <= k; l++) {
                        int a = i == 0 ? INT32_MIN : dp[p][j][l];
                        int b = j == 0 ? INT32_MIN : dp[q][j - 1][l];
                        int c = i == 0 && j == 0 ? 0 : max(a, b);
                        if (coins[i][j] >= 0 || k == l) {
                            c += coins[i][j];
                        }
                        dp[q][j][k] = max(dp[q][j][k], c);
                    }
                }
            }
            swap(p, q);
        }
        return dp[p][n - 1][2];
    }
};
