#include <vector>


using namespace std;


class Solution {
   public:
    int maxAdjacentDistance(vector<int>& nums) {
        int n = nums.size();
        int res = abs(nums[0] - nums[n - 1]);
        for (int i = 0; i < n - 1; i++) {
            int d = abs(nums[i] - nums[i + 1]);
            if (res < d) {
                res = d;
            }
        }
        return res;
    }
};
