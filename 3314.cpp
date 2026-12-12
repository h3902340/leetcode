using namespace std;


class Solution {
   public:
    vector<int> minBitwiseArray(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            if (nums[i] & 1) {
                nums[i] = nums[i] ^ (1 << (__builtin_ctz(~nums[i]) - 1));
            } else {
                nums[i] = -1;
            }
        }
        return nums;
    }
};
