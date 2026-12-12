#include <string>
#include <vector>
using namespace std;

class Solution {
   public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        int a = -1e9, b = -1e9;
        for (int i = 0; i < n; i++) {
            int x = abs(nums[i]);
            if (x > a) {
                b = a;
                a = x;
            } else if (x > b) {
                b = x;
            }
        }
        return 1LL * a * b * 1e5;
    }
};
