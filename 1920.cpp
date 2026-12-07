#include <vector>
using namespace std;

class Solution {
   public:
    vector<int> buildArray(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            nums[i] += ((nums[nums[i]] & 0b1111111111) << 10);
        }
        for (int i = 0; i < n; i++) {
            nums[i] = nums[i] >> 10;
        }
        return nums;
    }
};

// [0,1,2,4,5,3]
