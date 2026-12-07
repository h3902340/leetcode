using namespace std;


class Solution {
   public:
    vector<int> leftRightDifference(vector<int>& nums) {
        int n = nums.size();
        for (int i = 1; i < n; i++) {
            nums[i] += nums[i - 1];
        }
        int r = 0;
        for (int i = n - 1; i >= 1; i--) {
            int t = nums[i] - nums[i - 1];
            nums[i] = abs(nums[i - 1] - r);
            r += t;
        }
        nums[0] = abs(r);
        return nums;
    }
};
