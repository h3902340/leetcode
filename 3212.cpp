using namespace std;


struct Data {
    int x;
    int y;
};
class Solution {
   public:
    int numberOfSubmatrices(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<Data>> dp(m, vector<Data>(n));
        int res = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 'X') {
                    dp[i][j].x++;
                } else if (grid[i][j] == 'Y') {
                    dp[i][j].y++;
                }
                if (i > 0) {
                    dp[i][j].x += dp[i - 1][j].x;
                    dp[i][j].y += dp[i - 1][j].y;
                }
                if (j > 0) {
                    dp[i][j].x += dp[i][j - 1].x;
                    dp[i][j].y += dp[i][j - 1].y;
                }
                if (i > 0 && j > 0) {
                    dp[i][j].x -= dp[i - 1][j - 1].x;
                    dp[i][j].y -= dp[i - 1][j - 1].y;
                }
                if (dp[i][j].x == dp[i][j].y && dp[i][j].x > 0) {
                    res++;
                }
            }
        }
        return res;
    }
};
