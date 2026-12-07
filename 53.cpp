#include <vector>


using namespace std;


class Solution {
   public:
    int maxSubArray(vector<int>& nums) {
        int n = nums.size();
        int cur = 0;
        int best = INT32_MIN;
        for (auto x : nums) {
            cur = max(x, cur + x);
            if (best < cur) {
                best = cur;
            }
        }
        return best;
    }
};
