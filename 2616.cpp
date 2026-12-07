#include <vector>


using namespace std;


class Solution {
   public:
    int minimizeMax(vector<int>& nums, int p) {
        if (p == 0) return 0;
        int n = nums.size();
        sort(nums.begin(), nums.end());
        int l = INT32_MAX;
        int r = INT32_MIN;
        for (int i = 1; i < n; i++) {
            int d = nums[i] - nums[i - 1];
            nums[i - 1] = d;
            if (l > d) {
                l = d;
            }
            if (r < d) {
                r = d;
            }
        }
        int res = r;
        while (l <= r) {
            int mid = (l + r) >> 1;
            int c = 0;
            for (int i = 0; i < n - 1; i++) {
                if (nums[i] <= mid) {
                    c++;
                    i++;
                }
            }
            if (c < p) {
                l = mid + 1;
            } else {
                r = mid - 1;
                res = mid;
            }
        }
        return res;
    }
};
