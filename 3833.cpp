using namespace std;


class Solution {
   public:
    int dominantIndices(vector<int>& nums) {
        int n = nums.size();
        int res = 0;
        int len = 1;
        for (int i = n - 2; i >= 0; i--) {
            if (nums[i] > (double)nums[i + 1] / len) {
                res++;
            }
            nums[i] += nums[i + 1];
            len++;
        }
        return res;
    }
};
