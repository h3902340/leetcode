#include <vector>


using namespace std;


class Solution {
   public:
    vector<vector<int>> permute(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> res;
        perm(0, n, nums, res);
        return res;
    }
    void perm(int i, int n, vector<int>& nums, vector<vector<int>>& res) {
        if (i == n) {
            int k = res.size();
            res.push_back(vector<int>(n));
            for (int j = 0; j < n; j++) {
                res[k][j] = nums[j];
            }
            return;
        }
        for (int j = i; j < n; j++) {
            swap(nums[i], nums[j]);
            perm(i + 1, n, nums, res);
            swap(nums[i], nums[j]);
        }
    }
};
