using namespace std;


#define ll long long
class Solution {
   public:
    long long minIncrease(vector<int>& nums) {
        int n = nums.size();
        ll a = 0;
        for (int i = n - 2; i >= 1; i -= 2) {
            int c = max(nums[i - 1], nums[i + 1]);
            if (nums[i] <= c) {
                a = a + c - nums[i] + 1;
            }
        }
        if (n & 1) {
            return a;
        }
        ll res = a;
        for (int i = 1; i < n - 2; i += 2) {
            int c = max(nums[i - 1], nums[i + 1]);
            if (nums[i] <= c) {
                a = a + c - nums[i] + 1;
            }
            c = max(nums[i], nums[i + 2]);
            if (nums[i + 1] <= c) {
                a = a - (c - nums[i + 1] + 1);
            }
            res = min(res, a);
        }
        return res;
    }
};
