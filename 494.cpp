using namespace std;


const int S = 1000;
int dp[S + 1];
#define ll long long
class Solution {
   public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int n = nums.size();
        int s = 0;
        for (int i = 0; i < n; i++) {
            s += nums[i];
        }
        s -= target;
        if (s < 0 || s % 2 == 1) {
            return 0;
        }
        s /= 2;
        for (int i = 0; i <= s; i++) {
            dp[i] = 0;
        }
        dp[0] = 1;
        for (int i = 0; i < n; i++) {
            for (int j = s - nums[i]; j >= 0; j--) {
                dp[nums[i] + j] += dp[j];
            }
        }
        return dp[s];
    }
};
