using namespace std;


class Solution {
   public:
    bool check(vector<int>& nums) {
        int n = nums.size();
        int ok = 2;
        for (int i = 1; i < n; i++) {
            if (nums[i - 1] > nums[i]) {
                ok--;
            }
        }
        if (ok == 2) {
            return true;
        }
        if (ok == 1) {
            return nums[0] >= nums[n - 1];
        }
        return false;
    }
};
