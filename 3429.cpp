#include <vector>


using namespace std;


class Solution {
   public:
    long long minCost(int n, vector<vector<int>>& cost) {
        n >>= 1;
        vector<vector<long long>> dp(3, vector<long long>(3));
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (i == j) continue;
                dp[i][j] = cost[n - 1][i] + cost[n][j];
            }
        }
        vector<vector<long long>> tmp(3, vector<long long>(3));
        for (int k = 1; k < n; k++) {
            for (int i = 0; i < 3; i++) {
                for (int j = 0; j < 3; j++) {
                    if (i == j) continue;
                    long long c = cost[n - 1 - k][i] + cost[n + k][j];
                    long long d = -1;
                    for (int i2 = 0; i2 < 3; i2++) {
                        if (i == i2) continue;
                        for (int j2 = 0; j2 < 3; j2++) {
                            if (j == j2) continue;
                            if (i2 == j2) continue;
                            if (d == -1 || d > dp[i2][j2]) {
                                d = dp[i2][j2];
                            }
                        }
                    }
                    tmp[i][j] = c + d;
                }
            }
            swap(dp, tmp);
        }
        long long res = -1;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (i == j) continue;
                if (res == -1 || res > dp[i][j]) {
                    res = dp[i][j];
                }
            }
        }
        return res;
    }
};
