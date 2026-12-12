using namespace std;


class Solution {
   public:
    int finalElement(vector<int>& nums) {
        int n = nums.size();
        return nums[0] > nums[n - 1] ? nums[0] : nums[n - 1];
    }
};
