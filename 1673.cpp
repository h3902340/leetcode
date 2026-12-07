#include <vector>


using namespace std;


class Solution {
   public:
    vector<int> mostCompetitive(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> res(k);
        int r = -1;
        for (int i = 0; i < n; i++) {
            while (r >= 0 && res[r] > nums[i] && k < r + 1 + n - i) {
                r--;
            }
            if (k == r + 1 + n - i) {
                for (; i < n; i++) {
                    res[++r] = nums[i];
                }
            } else if (r + 1 < k) {
                res[++r] = nums[i];
            }
        }
        return res;
    }
};
