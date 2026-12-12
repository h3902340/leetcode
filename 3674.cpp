using namespace std;


class Solution {
   public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        int a = nums[0];
        for (int i = 1; i < n; i++) {
            if (nums[i] != a) {
                return 1;
            }
        }
        return 0;
    }
};
