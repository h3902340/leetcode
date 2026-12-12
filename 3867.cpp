#include <algorithm>


using namespace std;


int gcd(int a, int b) {
    int atz = __builtin_ctz(a);
    int btz = __builtin_ctz(b);
    int d = min(atz, btz);
    a >>= atz;
    b >>= btz;
    while (a != b) {
        if (a < b) {
            swap(a, b);
        }
        a -= b;
        a >>= __builtin_ctz(a);
    }
    return a <<= d;
}

class Solution {
   public:
    long long gcdSum(vector<int>& nums) {
        int n = nums.size();
        vector<int> mx(n);
        vector<int> prefixGcd(n);
        mx[0] = nums[0];
        prefixGcd[0] = gcd(nums[0], mx[0]);
        for (int i = 1; i < n; i++) {
            mx[i] = max(mx[i - 1], nums[i]);
            prefixGcd[i] = gcd(nums[i], mx[i]);
        }
        sort(begin(prefixGcd), end(prefixGcd));
        long long res = 0;
        for (int i = 0; i < (n >> 1); i++) {
            res += gcd(prefixGcd[i], prefixGcd[n - 1 - i]);
        }
        return res;
    }
};
