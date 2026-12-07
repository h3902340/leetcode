using namespace std;


class Solution {
   public:
    int findLHS(vector<int>& nums) {
        int n = nums.size();
        int res = 0;
        sort(nums.begin(), nums.end());
        int i = 0;
        int len = 1;
        while (i < n) {
            while (i + 1 < n && nums[i] == nums[i + 1]) {
                i++;
                len++;
            }
            if (i + 1 == n) break;
            if (nums[i] + 1 == nums[i + 1]) {
                int tmp = len;
                i++;
                len++;
                while (i + 1 < n && nums[i] == nums[i + 1]) {
                    i++;
                    len++;
                }
                if (res < len) {
                    res = len;
                }
                len -= tmp;
            } else {
                i++;
                len = 1;
            }
        }
        return res;
    }
};
