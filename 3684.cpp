using namespace std;


class Solution {
   public:
    vector<int> maxKDistinct(vector<int>& nums, int k) {
        int n = nums.size();
        sort(nums.begin(), nums.end(), greater<int>());
        vector<int> res;
        res.push_back(nums[0]);
        int j = 1;
        for (int i = 1; i < n; i++) {
            if (j == k) {
                break;
            }
            if (res[j - 1] == nums[i]) {
                continue;
            }
            res.push_back(nums[i]);
            j++;
        }
        return res;
    }
};
