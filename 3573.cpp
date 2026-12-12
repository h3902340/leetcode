#include <vector>


using namespace std;


#define ll long long
const int N = 1e3;
const int K = N >> 1;
// 0: nothing, 1: buy, 2: sell
ll dp[K + 1][3];

class Solution {
public:
    long long maximumProfit(vector<int>& prices, int k) {
        int n = prices.size();
        for (int j = 0; j <= k; j++) {
            dp[j][0] = 0;
            dp[j][1] = -prices[0];
            dp[j][2] = prices[0];
        }
        for (int i = 1; i < n; i++) {
            if (dp[0][1] < -prices[i]) {
                dp[0][1] = -prices[i];
            }
            if (dp[0][2] < prices[i]) {
                dp[0][2] = prices[i];
            }
            int cap = min((i + 1) >> 1, k);
            for (int j = 1; j <= cap; j++) {
                if (dp[j][1] < dp[j][0] - prices[i]) {
                    dp[j][1] = dp[j][0] - prices[i];
                }
                if (dp[j][2] < dp[j][0] + prices[i]) {
                    dp[j][2] = dp[j][0] + prices[i];
                }
                if (dp[j][0] < dp[j - 1][1] + prices[i]) {
                    dp[j][0] = dp[j - 1][1] + prices[i];
                }
                if (dp[j][0] < dp[j - 1][2] - prices[i]) {
                    dp[j][0] = dp[j - 1][2] - prices[i];
                }
            }
            if ((i & 1) == 0) {
                dp[cap + 1][0] = dp[cap][0];
                dp[cap + 1][1] = dp[cap][1];
                dp[cap + 1][2] = dp[cap][2];
            }
        }
        return dp[k][0];
    }
};
