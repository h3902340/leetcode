#include <vector>


using namespace std;


const int NUMLO = 0;
const int NUMHI = 1e5;
const int K = 1e5;
int interval[NUMHI - NUMLO + K * 2 + 2];
class Solution {
   public:
    int maximumBeauty(vector<int>& nums, int k) {
        int n = nums.size();
        int lo = NUMHI + 1;
        int hi = NUMLO - 1;
        for (int i = 0; i < n; i++) {
            if (lo > nums[i]) {
                lo = nums[i];
            }
            if (hi < nums[i]) {
                hi = nums[i];
            }
        }
        for (int i = 0; i < hi - lo + k * 2 + 2; i++) {
            interval[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            interval[nums[i] - lo]++;
            interval[nums[i] - lo + k * 2 + 1]--;
        }
        int maxCount = interval[0];
        for (int i = 1; i < hi - lo + k * 2 + 2; i++) {
            interval[i] += interval[i - 1];
            if (maxCount < interval[i]) {
                maxCount = interval[i];
            }
        }
        return maxCount;
    }
};
