#include <vector>
using namespace std;
#define ll long long

class Solution {
   public:
    int maxRotateFunction(vector<int>& nums) {
        int n = nums.size();
        int a = 0;
        ll s = 0;
        for (int i = 0; i < n; i++) {
            a += nums[i];
            s += 1LL * i * nums[i];
        }
        ll res = s;
        for (int i = 0; i < n - 1; i++) {
            s = s - a + nums[i] * n;
            res = max(res, s);
        }
        return res;
    }
};
