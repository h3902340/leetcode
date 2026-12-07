#include <vector>


using namespace std;


vector<int> pre(2);
vector<int> cur(2);

class Solution {
   public:
    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];
        // not robbing house 0
        pre[0] = 0;
        pre[1] = nums[1];
        for (int i = 2; i < n; i++) {
            cur[0] = max(pre[1], pre[0]);
            cur[1] = pre[0] + nums[i];
            swap(pre, cur);
        }
        int best = max(pre[0], pre[1]);
        // rob house 0
        int best2 = nums[0];
        if (n > 3) {
            pre[0] = 0;
            pre[1] = nums[2];
            for (int i = 3; i < n - 1; i++) {
                cur[0] = max(pre[1], pre[0]);
                cur[1] = pre[0] + nums[i];
                swap(pre, cur);
            }
            best2 += max(pre[0], pre[1]);
        }
        return max(best, best2);
    }
};
