#include <vector>


using namespace std;


class Solution {
   public:
    int numSubarraysWithSum(vector<int>& nums, int goal) {
        int n = nums.size();
        if (goal == 0) {
            return atMostK(nums, n, goal);
        }
        return atMostK(nums, n, goal) - atMostK(nums, n, goal - 1);
    }
    int atMostK(vector<int>& nums, int n, int k) {
        int res = 0;
        int i = 0;
        int c = 0;
        for (int j = 0; j < n; j++) {
            c += nums[j];
            while (c > k) {
                c -= nums[i++];
            }
            res += j - i + 1;
        }
        return res;
    }
};
