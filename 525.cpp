using namespace std;


class Solution {
   public:
    int findMaxLength(vector<int>& nums) {
        int n = nums.size();
        vector<int> diff(n * 2 + 1, -2);
        int d = n;
        diff[n] = -1;
        int res = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] == 0) {
                d--;
            } else {
                d++;
            }
            if (diff[d] != -2) {
                res = max(res, i - diff[d]);
            } else {
                diff[d] = i;
            }
        }
        return res;
    }
};
