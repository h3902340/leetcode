#include <vector>


using namespace std;


class Solution {
   public:
    long long maximumProduct(vector<int>& nums, int m) {
        int n = nums.size();
        long long res = (long long)nums[0] * nums[m - 1];
        int leftMax = nums[0];
        int leftMin = nums[0];
        int j = 1;
        for (int i = m; i < n; i++) {
            if (leftMax < nums[j]) {
                leftMax = nums[j];
            }
            if (leftMin > nums[j]) {
                leftMin = nums[j];
            }
            long long prod = (long long)leftMax * nums[i];
            if (res < prod) {
                res = prod;
            }
            prod = (long long)leftMin * nums[i];
            if (res < prod) {
                res = prod;
            }
            j++;
        }
        return res;
    }
};
