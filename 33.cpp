#include <vector>


using namespace std;


class Solution {
   public:
    int search(vector<int>& nums, int target) {
        int n = nums.size();
        int l = 0;
        int r = n - 1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (target == nums[mid]) return mid;
            if (target == nums[r]) return r;
            if (target == nums[l]) return l;
            if (nums[mid] < nums[r]) {
                if (target < nums[r] && nums[mid] < target) {
                    l = mid + 1;
                } else {
                    r = mid - 1;
                }
            } else {
                if (target < nums[mid] && nums[r] < target) {
                    r = mid - 1;
                } else {
                    l = mid + 1;
                }
            }
        }
        return -1;
    }
};
