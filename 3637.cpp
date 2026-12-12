using namespace std;


class Solution {
   public:
    bool isTrionic(vector<int>& nums) {
        int n = nums.size();
        if (nums[0] >= nums[1]) {
            return false;
        }
        bool down = 0;
        int cnt = 0;
        for (int i = 2; i < n; i++) {
            if (nums[i - 1] == nums[i]) {
                return false;
            }
            bool a = nums[i - 1] > nums[i];
            cnt += a ^ down;
            if (cnt == 3) {
                return false;
            }
            down = a;
        }
        return cnt == 2;
    }
};
