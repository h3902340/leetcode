using namespace std;


#define ll long long
class Solution {
   public:
    int minimumK(vector<int>& nums) {
        int n = nums.size();
        int l = 1;
        int r = 1e5;
        int res = r;
        while (l <= r) {
            int mid = (l + r) >> 1;
            ll mid2 = (ll)mid * mid;
            ll a = 0;
            for (int i = 0; i < n; i++) {
                a += (nums[i] + mid - 1) / mid;
            }
            if (a > mid2) {
                l = mid + 1;
            } else {
                res = mid;
                r = mid - 1;
            }
        }
        return res;
    }
};
