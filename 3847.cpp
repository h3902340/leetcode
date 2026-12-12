using namespace std;


class Solution {
   public:
    int scoreDifference(vector<int>& nums) {
        int n = nums.size();
        int res = 0;
        bool first = true;
        for (int i = 0; i < n; i++) {
            if (nums[i] & 1) {
                first ^= 1;
            }
            if ((i + 1) % 6 == 0) {
                first ^= 1;
            }
            if (first) {
                res += nums[i];
            } else {
                res -= nums[i];
            }
        }
        return res;
    }
};
