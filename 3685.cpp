using namespace std;


// TODO: someone has faster solution
const int K = 4e3;
bool dp[K + 1];
class Solution {
   public:
    vector<bool> subsequenceSumAfterCapping(vector<int>& nums, int k) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        vector<bool> res(n);
        for (int i = 1; i <= k; i++) {
            dp[i] = false;
        }
        dp[0] = true;
        int i = 0;
        for (int x = 1; x <= n; x++) {
            while (i < n && nums[i] < x) {
                for (int w = k; w >= nums[i]; w--) {
                    if (dp[w]) {
                        continue;
                    }
                    dp[w] = dp[w - nums[i]];
                }
                i++;
            }
            if (dp[k]) {
                res[x - 1] = true;
                continue;
            }
            int cap = n - i;
            int w = k;
            for (int j = 1; j <= cap; j++) {
                w -= x;
                if (w < 0) {
                    break;
                }
                if (dp[w]) {
                    res[x - 1] = true;
                    break;
                }
            }
        }
        return res;
    }
};
