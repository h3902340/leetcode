using namespace std;


class Solution {
   public:
    vector<int> replaceNonCoprimes(vector<int>& nums) {
        int n = nums.size();
        int i = 0;
        for (int j = 1; j < n; j++) {
            int b = nums[j];
            while (i >= 0) {
                int g = gcd(nums[i], b);
                if (g == 1) {
                    break;
                }
                b = nums[i] / g * b;
                i--;
            }
            nums[++i] = b;
        }
        nums.resize(i + 1);
        return nums;
    }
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
};
