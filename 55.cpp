#include <vector>


using namespace std;


class Solution {
   public:
    bool canJump(vector<int>& nums) {
        int n = nums.size();
        int zeroIndex = -1;
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] == 0) {
                if (zeroIndex == -1) {
                    zeroIndex = i;
                }
            } else {
                if (zeroIndex != -1) {
                    if (i + nums[i] > zeroIndex) {
                        zeroIndex = -1;
                    }
                }
            }
        }
        if (zeroIndex == -1) {
            return true;
        }
        return false;
    }
};
