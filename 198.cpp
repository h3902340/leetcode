#include <vector>


using namespace std;


vector<int> pre(2);
vector<int> cur(2);
class Solution {
   public:
    int rob(vector<int>& nums) {
        int n = nums.size();
        pre[0] = 0;
        pre[1] = nums[0];
        for (int i = 1; i < n; i++) {
            cur[0] = max(pre[0], pre[1]);
            cur[1] = pre[0] + nums[i];
            swap(pre, cur);
        }
        return max(pre[0], pre[1]);
    }
};
