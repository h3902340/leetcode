using namespace std;


class Solution {
   public:
    int evenNumberBitwiseORs(vector<int>& nums) {
        int n = nums.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] & 1) {
                continue;
            }
            res |= nums[i];
        }
        return res;
    }
};
