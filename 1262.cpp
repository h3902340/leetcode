using namespace std;


const int D = 3;
int dp[2][D];

class Solution {
   public:
    int maxSumDivThree(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < D; i++) {
            dp[0][i] = 0;
        }
        dp[0][nums[0] % D] = nums[0];
        bool p = false;
        for (int i = 1; i < n; i++) {
            p = !p;
            int r = nums[i] % D;
            for (int j = 0; j < D; j++) {
                int k = (j - r + D) % D;
                dp[p][j] = dp[!p][j];
                if (dp[!p][k] == 0) {
                    if (j == r) {
                        dp[p][j] = max(dp[p][j], nums[i]);
                    }
                } else {
                    dp[p][j] = max(dp[p][j], dp[!p][k] + nums[i]);
                }
            }
        }
        return dp[p][0];
    }
};
