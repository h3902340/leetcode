using namespace std;


#define ll long long
const int N = 1e5;
ll dp[3];

class Solution {
   public:
    long long minIncrementOperations(vector<int>& nums, int k) {
        int n = nums.size();
        for (int i = 0; i < 3; i++) {
            if (nums[i] < k) {
                dp[i] = k - nums[i];
            } else {
                dp[i] = 0;
            }
        }
        for (int i = 3; i < n; i++) {
            ll a = dp[0];
            for (int j = 1; j < 3; j++) {
                a = min(a, dp[j]);
            }
            if (nums[i] < k) {
                a += k - nums[i];
            }
            dp[0] = dp[1];
            dp[1] = dp[2];
            dp[2] = a;
        }
        ll res = dp[0];
        for (int j = 1; j < 3; j++) {
            res = min(res, dp[j]);
        }
        return res;
    }
};
