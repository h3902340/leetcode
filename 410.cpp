using namespace std;


class Solution {
   public:
    int splitArray(vector<int>& nums, int k) {
        int n = nums.size();
        int l = 0;
        int r = 0;
        for (int i = 0; i < n; i++) {
            l = max(l, nums[i]);
            r += nums[i];
        }
        int res = r;
        while (l <= r) {
            int mid = (l + r) >> 1;
            int sum = 0;
            int a = k;
            bool fail = false;
            for (int i = 0; i < n; i++) {
                if (nums[i] > mid) {
                    fail = true;
                    break;
                }
                sum += nums[i];
                if (sum > mid) {
                    if (a == 1) {
                        fail = true;
                        break;
                    }
                    sum = nums[i];
                    a--;
                }
            }
            if (fail) {
                l = mid + 1;
            } else {
                res = mid;
                r = mid - 1;
            }
        }
        return res;
    }
};
