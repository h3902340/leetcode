#include <vector>


using namespace std;


// same as LC 123
const int N = 1e5;
const int K = 1e2;
int dp[N][K + 1];

class Solution {
   public:
    int maxProfit(int k, vector<int>& prices) {
        int n = prices.size();
        for (int i = 0; i < n; i++) {
            dp[i][0] = 0;
        }
        for (int j = 0; j <= k; j++) {
            dp[0][j] = 0;
        }
        for (int j = 1; j <= k; j++) {
            int mx = INT32_MIN;
            for (int i = 1; i < n; i++) {
                int a = dp[i - 1][j - 1] - prices[i - 1];
                if (mx < a) {
                    mx = a;
                }
                dp[i][j] = max(dp[i - 1][j], prices[i] + mx);
            }
        }
        return dp[n - 1][k];
    }
};
