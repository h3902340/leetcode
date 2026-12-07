#include <vector>


using namespace std;


class Solution {
   public:
    int minSubArrayLen(int target, vector<int>& nums) {
        int n = nums.size();
        int res = 0;
        int i = 0;
        int a = 0;
        for (int j = 0; j < n; j++) {
            a += nums[j];
            while (i < j && a >= target) {
                if (a - nums[i] < target) {
                    break;
                }
                a -= nums[i];
                i++;
            }
            if (a >= target) {
                int len = j - i + 1;
                if (res == 0 || res > len) {
                    res = len;
                }
            }
        }
        return res;
    }
};
