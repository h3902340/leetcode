using namespace std;


#define ll long long
const int K = 2e5;
ll prefix[K];
class Solution {
   public:
    long long maxSubarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        ll a = 0;
        for (int i = 0; i < k; i++) {
            a += nums[i];
        }
        ll res = a;
        prefix[0] = a;
        int cap = min(k, n - k + 1);
        for (int i = 1; i < cap; i++) {
            a = a - nums[i - 1] + nums[i - 1 + k];
            prefix[i] = a;
            res = max(res, a);
        }
        int j = 0;
        cap = n + 1 - k;
        for (int i = k; i < cap; i++) {
            a = a - nums[i - 1] + nums[i - 1 + k];
            prefix[j] = max(prefix[j] + a, a);
            res = max(res, prefix[j]);
            j++;
            if (j == k) {
                j -= k;
            }
        }
        return res;
    }
};
