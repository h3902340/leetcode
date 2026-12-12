#include <vector>


using namespace std;


const int N = 250;
int memo[N + 1][N + 1];
class Solution {
   public:
    int minXor(vector<int>& nums, int k) {
        int n = nums.size();
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= n; j++) {
                memo[i][j] = -1;
            }
        }
        return dfs(0, n, nums, k);
    }
    int dfs(int i, int n, vector<int>& nums, int k) {
        if (memo[i][k] != -1) {
            return memo[i][k];
        }
        int res = 0;
        if (k == 1) {
            for (int j = i; j < n; j++) {
                res ^= nums[j];
            }
            memo[i][k] = res;
            return res;
        }
        if (n - i == k) {
            for (int j = i; j < n; j++) {
                res = max(res, nums[j]);
            }
            memo[i][k] = res;
            return res;
        }
        res = INT32_MAX;
        int a = 0;
        for (int j = i; j < n; j++) {
            if (n - j < k) break;
            a ^= nums[j];
            int b = max(a, dfs(j + 1, n, nums, k - 1));
            res = min(res, b);
        }
        memo[i][k] = res;
        return res;
    }
};
