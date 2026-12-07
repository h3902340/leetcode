#include <vector>


using namespace std;


class Solution {
   public:
    void sortColors(vector<int>& nums) {
        int n = nums.size();
        int i = -1;
        int j = n;
        for (int k = 0; k < j; k++) {
            switch (nums[k]) {
                case 0:
                    swap(nums[k], nums[++i]);
                    break;
                case 1:
                    continue;
                case 2:
                    j--;
                    while (j >= 0 && nums[j] == 2) {
                        j--;
                    }
                    if (j <= k) {
                        break;
                    }
                    swap(nums[k], nums[j]);
                    if (nums[k] == 0) {
                        swap(nums[k], nums[++i]);
                    }
                    break;
            }
        }
    }
};
