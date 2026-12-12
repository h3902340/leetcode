using namespace std;


class Solution {
   public:
    int minAbsoluteDifference(vector<int>& nums) {
        int n = nums.size();
        int a = -1;
        int b = -1;
        int res = -1;
        for (int i = 0; i < n; i++) {
            if (nums[i] == 1) {
                a = i;
            } else if (nums[i] == 2) {
                b = i;
            }
            if (a != -1 && b != -1) {
                if (res == -1) {
                    res = abs(a - b);
                } else {
                    res = min(res, abs(a - b));
                }
            }
        }
        return res;
    }
};
