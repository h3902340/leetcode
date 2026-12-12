using namespace std;


#define ll long long
const int N = 1e5;
const int K = 1e5;
ll dp[N];
int idx[K];

class Solution {
   public:
    long long minArraySum(vector<int>& nums, int k) {
        int n = nums.size();
        for (int i = 0; i < k; i++) {
            idx[i] = -1;
        }
        int s = nums[n - 1] % k;
        if (s == 0) {
            dp[n - 1] = 0;
        } else {
            dp[n - 1] = nums[n - 1];
        }
        idx[s] = n - 1;
        for (int i = n - 2; i >= 0; i--) {
            s = (s + nums[i]) % k;
            if (s == 0) {
                dp[i] = 0;
                continue;
            }
            dp[i] = nums[i] + dp[i + 1];
            int j = idx[s];
            if (j != -1) {
                dp[i] = min(dp[i], dp[j]);
            }
            idx[s] = i;
        }
        return dp[0];
    }
};
