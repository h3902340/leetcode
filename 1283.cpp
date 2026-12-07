#include <vector>


using namespace std;


class Solution {
   public:
    int smallestDivisor(vector<int>& nums, int threshold) {
        int n = nums.size();
        int l = 1;
        int r = 0;
        for (int i = 0; i < n; i++) {
            if (r < nums[i]) {
                r = nums[i];
            }
        }
        int res = r;
        while (l <= r) {
            int mid = (l + r) >> 1;
            int c = 0;
            for (int i = 0; i < n; i++) {
                c += (nums[i] - 1) / mid + 1;
            }
            if (c > threshold) {
                l = mid + 1;
            } else {
                r = mid - 1;
                res = mid;
            }
        }
        return res;
    }
};
