#include <vector>


using namespace std;


class Solution {
   public:
    int maximumDifference(vector<int>& nums) {
        int n = nums.size();
        int res = -1;
        int cur = nums[0];
        for (int i = 1; i < n; i++) {
            int diff = nums[i] - cur;
            if (diff > 0) {
                if (res < diff) {
                    res = diff;
                }
            } else if (diff < 0) {
                cur = nums[i];
            }
        }
        return res;
    }
};
