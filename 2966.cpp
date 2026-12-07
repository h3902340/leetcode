#include <vector>


using namespace std;


class Solution {
   public:
    vector<vector<int>> divideArray(vector<int>& nums, int k) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        vector<vector<int>> res(n / 3, vector<int>(3));
        bool bad = false;
        for (int i = 0; i < n / 3; i++) {
            int pre = -1;
            for (int j = 0; j < 3; j++) {
                int index = i * 3 + j;
                if (pre == -1) {
                    res[i][j] = nums[index];
                    pre = nums[index];
                } else if (nums[index] - pre <= k) {
                    res[i][j] = nums[index];
                } else {
                    res.clear();
                    bad = true;
                    break;
                }
            }
            if (bad) {
                break;
            }
        }
        return res;
    }
};
