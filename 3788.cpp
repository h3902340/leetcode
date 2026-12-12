using namespace std;


#define ll long long
class Solution {
   public:
    long long maximumScore(vector<int>& nums) {
        int n = nums.size();
        ll a = 0;
        for (int i = 0; i < n - 1; i++) {
            a += nums[i];
        }
        int b = nums[n - 1];
        ll res = a - b;
        for (int i = n - 2; i >= 1; i--) {
            a -= nums[i];
            b = min(b, nums[i]);
            res = max(res, a - b);
        }
        return res;
    }
};
