#include <bitset>


using namespace std;


const int U = 1e5;
bitset<U + 1> b;

class Solution {
   public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        b = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (b.test(nums[i])) {
                return i / 3 + 1;
            }
            b.set(nums[i]);
        }
        return 0;
    }
};
