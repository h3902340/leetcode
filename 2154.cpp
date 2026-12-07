#include <bitset>


using namespace std;


const int U = 1000;
bitset<U + 1> bit;

class Solution {
   public:
    int findFinalValue(vector<int>& nums, int original) {
        int n = nums.size();
        bit = 0;
        for (int i = 0; i < n; i++) {
            bit.set(nums[i]);
        }
        while (bit.test(original)) {
            original <<= 1;
            if (original > U) {
                break;
            }
        }
        return original;
    }
};
