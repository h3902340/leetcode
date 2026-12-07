using namespace std;


class Solution {
   public:
    bool isGood(vector<int>& nums) {
        int n = nums.size() - 1;
        for (int i = 0; i < n; i++) {
            while (nums[i] != i + 1) {
                if (nums[i] > n || nums[i] < 1) {
                    return false;
                }
                if (nums[i] == n) {
                    if (nums[nums[i] - 1] != n) {
                        swap(nums[i], nums[nums[i] - 1]);
                    } else if (nums[nums[i]] != n) {
                        swap(nums[i], nums[nums[i]]);
                    } else {
                        return false;
                    }
                } else {
                    if (nums[nums[i] - 1] != nums[i]) {
                        swap(nums[i], nums[nums[i] - 1]);
                    } else {
                        return false;
                    }
                }
            }
        }
        if (nums[n] != n) {
            return false;
        }
        return true;
    }
};
