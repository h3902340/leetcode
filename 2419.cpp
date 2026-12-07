using namespace std;


class Solution {
   public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int a = nums[0];
        int c = 1;
        int res = 1;
        for (int i = 1; i < n; i++) {
            if (a < nums[i]) {
                a = nums[i];
                c = 1;
                res = 1;
            } else if (a == nums[i]) {
                c++;
            } else {
                if (res < c) {
                    res = c;
                }
                c = 0;
            }
        }
        if (res < c) {
            res = c;
        }
        return res;
    }
};
