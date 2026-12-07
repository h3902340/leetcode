using namespace std;


const int M = 100;
const int N = 100;
int dp[M + 1][N + 1];

class Solution {
   public:
    int findMaxForm(vector<string>& strs, int m, int n) {
        for (int i = m; i >= 0; i--) {
            for (int j = n; j >= 0; j--) {
                dp[i][j] = 0;
            }
        }
        for (auto& s : strs) {
            int zero = 0;
            int one = 0;
            for (auto& c : s) {
                if (c == '0') {
                    zero++;
                } else {
                    one++;
                }
            }
            for (int i = m; i >= zero; i--) {
                for (int j = n; j >= one; j--) {
                    dp[i][j] = max(dp[i][j], dp[i - zero][j - one] + 1);
                }
            }
        }
        return dp[m][n];
    }
};
