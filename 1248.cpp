#include <vector>


using namespace std;


class Solution {
   public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        return atMostK(nums, k, n) - atMostK(nums, k - 1, n);
    }
    int atMostK(vector<int>& nums, int k, int n) {
        int i = 0;
        int c = 0;
        int res = 0;
        for (int j = 0; j < n; j++) {
            if (nums[j] & 1) {
                c++;
            }
            while (c > k) {
                if (nums[i] & 1) {
                    c--;
                }
                i++;
            }
            res += j - i + 1;
        }
        return res;
    }
};
