using namespace std;


class Solution {
   public:
    vector<int> findValidElements(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return nums;
        }
        vector<int> suf(n);
        int r = nums[n - 1];
        suf[n - 1] = r;
        for (int i = n - 2; i >= 0; i--) {
            suf[i] = max(suf[i + 1], nums[i]);
        }
        vector<int> res;
        res.push_back(nums[0]);
        int l = nums[0];
        for (int i = 1; i < n - 1; i++) {
            if (l < nums[i] || nums[i] > suf[i + 1]) {
                res.push_back(nums[i]);
            }
            l = max(l, nums[i]);
        }
        res.push_back(nums[n - 1]);
        return res;
    }
};
