using namespace std;


class Solution {
   public:
    int findMin(vector<int>& nums) {
        int n = nums.size();
        int l = 0;
        int r = n - 1;
        return f(l, r, nums, n);
    }
    int f(int l, int r, vector<int>& nums, int n) {
        while (l < r) {
            int mid = (l + r) >> 1;
            if (nums[mid] == nums[r]) {
                return min(f(l, mid, nums, n), f(mid + 1, r, nums, n));
            }
            if (nums[mid] < nums[r]) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        return nums[l];
    }
};
