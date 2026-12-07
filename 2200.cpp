#include <vector>


using namespace std;


class Solution {
   public:
    vector<int> findKDistantIndices(vector<int>& nums, int key, int k) {
        int n = nums.size();
        int j = 0;
        vector<int> res;
        for (int i = 0; i < n; i++) {
            if (nums[i] == key) {
                int x = max(j, i - k);
                int y = min(i + k, n - 1);
                while (x <= y) {
                    res.push_back(x);
                    x++;
                }
                j = y + 1;
            }
        }
        return res;
    }
};
