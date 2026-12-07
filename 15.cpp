#include <vector>


using namespace std;


class Solution {
   public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        int n = nums.size();
        vector<vector<int>> res;
        sort(nums.begin(), nums.end());
        for (int i = 0; i < n; i++) {
            int target = -nums[i];
            int j = i + 1;
            int k = n - 1;
            while (j < k) {
                int sum = nums[j] + nums[k];
                if (sum == target) {
                    res.push_back({nums[i], nums[j], nums[k]});
                    while (j + 1 < n && nums[j + 1] == nums[j]) {
                        j++;
                    }
                    j++;
                    k--;
                } else if (sum < target) {
                    j++;
                } else {
                    k--;
                }
            }
            while (i + 1 < n && nums[i + 1] == nums[i]) {
                i++;
            }
        }
        return res;
    }
};
