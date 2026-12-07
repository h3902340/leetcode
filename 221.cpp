using namespace std;


const int M = 300;
const int N = 300;
int dp[M][N];

class Solution {
   public:
    int maximalSquare(vector<vector<char>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();
        int res = 0;
        dp[0][0] = matrix[0][0] - '0';
        if (dp[0][0] == 1) {
            res = 1;
        }
        for (int i = 1; i < m; i++) {
            dp[i][0] = matrix[i][0] - '0';
            if (dp[i][0] == 1) {
                res = 1;
            }
        }
        for (int j = 1; j < n; j++) {
            dp[0][j] = matrix[0][j] - '0';
            if (dp[0][j] == 1) {
                res = 1;
            }
        }
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                if (matrix[i][j] == '0') {
                    dp[i][j] = 0;
                    continue;
                }
                int a = min(dp[i - 1][j], dp[i][j - 1]);
                a = min(a, dp[i - 1][j - 1]) + 1;
                dp[i][j] = a;
                res = max(res, a);
            }
        }
        return res * res;
    }
};
