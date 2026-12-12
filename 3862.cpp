using namespace std;


#define ll long long
class Solution {
   public:
    int smallestBalancedIndex(vector<int>& nums) {
        int n = nums.size();
        vector<ll> prefix(n + 1);
        for (int i = 0; i < n; i++) {
            prefix[i + 1] = prefix[i] + nums[i];
        }
        ll r = 1;
        int idx = -1;
        for (int i = n - 1; i >= 0; i--) {
            if (r == prefix[i]) {
                idx = i;
            } else if (r > prefix[i]) {
                break;
            }
            if (INT64_MAX / nums[i] < r) {
                break;
            }
            r *= nums[i];
        }
        return idx;
    }
};
