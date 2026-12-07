using namespace std;


int len[2];
class Solution {
   public:
    int longestSubarray(vector<int>& nums) {
        int n = nums.size();
        int res = 0;
        int j = 0;
        len[0] = 0;
        len[1] = 0;
        bool allOne = true;
        ;
        for (int i = 0; i < n; i++) {
            if (nums[i] == 1) {
                len[j]++;
            } else {
                if (j == 0) {
                    j = 1;
                } else {
                    res = max(res, len[0] + len[1]);
                    len[0] = len[1];
                    len[1] = 0;
                }
                allOne = false;
            }
        }
        if (allOne) {
            return n - 1;
        }
        res = max(res, len[0] + len[1]);
        return res;
    }
};
