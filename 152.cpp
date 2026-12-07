#include <vector>


using namespace std;


class Solution {
   public:
    int maxProduct(vector<int>& nums) {
        int n = nums.size();
        int res = INT32_MIN;
        int i = 0;
        int p = 1;
        bool hasZero = false;
        for (int j = 0; j < n; j++) {
            if (nums[j] == 0) {
                hasZero = true;
                while (i < j && p < 0) {
                    p /= nums[i];
                    i++;
                }
                if (i < j) {
                    if (res < p) {
                        res = p;
                    }
                }
                i = j + 1;
                p = 1;
            } else {
                p *= nums[j];
                if (res < p) {
                    res = p;
                }
            }
        }
        while (i < n && p < 0) {
            p /= nums[i];
            i++;
        }
        if (i < n) {
            if (res < p) {
                res = p;
            }
        }
        if (hasZero) {
            if (res < 0) {
                res = 0;
            }
        }
        return res;
    }
};
