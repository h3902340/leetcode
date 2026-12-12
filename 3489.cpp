#include <vector>


using namespace std;


const int M = 1000;
const int NUM = 1000;
int dp[M + 1][NUM + 1];

class Solution {
   public:
    int minZeroArray(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        int m = queries.size();
        int max = 0;
        for (int i = 0; i < n; i++) {
            int w = nums[i];
            int k = knapsack(i, w, m, queries);
            if (k == -1) {
                return -1;
            }
            if (max < k) {
                max = k;
            }
        }
        return max;
    }
    int knapsack(int i, int w, int k, vector<vector<int>>& queries) {
        for (int y = 0; y <= w; y++) {
            dp[0][y] = 0;
        }
        if (dp[0][w] == w) {
            return 0;
        }
        for (int x = 0; x < k; x++) {
            int l = queries[x][0];
            int r = queries[x][1];
            int v = queries[x][2];
            if (i < l || i > r) {
                for (int y = 0; y <= w; y++) {
                    dp[x + 1][y] = dp[x][y];
                }
                continue;
            }
            for (int y = 0; y <= w; y++) {
                if (y < v) {
                    dp[x + 1][y] = dp[x][y];
                } else {
                    dp[x + 1][y] = max(dp[x][y], dp[x][y - v] + v);
                }
            }
            if (dp[x + 1][w] == w) {
                return x + 1;
            }
        }
        return -1;
    }
};
