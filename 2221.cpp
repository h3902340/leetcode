using namespace std;


int mul(int a, int b, int p) { return a * b % p; }
int pow(int a, int b, int p) {
    if (a == 0) return 0;
    if (a == 1) return 1;
    if (b == 0) return 1;
    if (b & 1) {
        int temp = pow(a, b - 1, p);
        return mul(a, temp, p);
    }
    int temp = pow(a, b >> 1, p);
    return mul(temp, temp, p);
}
int inv(int a, int p) { return pow(a, p - 2, p); }

class Solution {
   public:
    int triangularSum(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) {
            return nums[0];
        }
        int a = 0;  // 2^a
        int b = 0;  // (5^b)c
        int c = 1;
        int d = 1;
        int res = nums[0] + nums[n - 1];
        for (int i = 1; i < n - 1; i++) {
            int e = n - i;
            while (e % 5 == 0) {
                e /= 5;
                b++;
            }
            c = c * e % 5;
            while (e % 2 == 0) {
                e >>= 1;
                a++;
            }
            e = i;
            while (e % 5 == 0) {
                e /= 5;
                b--;
            }
            c = c * inv(e, 5) % 5;
            while (e % 2 == 0) {
                e >>= 1;
                a--;
            }
            if (b == 0) {
                if ((a == 0 && (c % 2 == 1)) || (a > 0 && (c % 2 == 0))) {
                    d = c;
                } else {
                    d = c + 5;
                }
            } else {
                if (a == 0) {
                    d = 5;
                } else {
                    d = 0;
                }
            }
            res += nums[i] * d;
        }
        return res % 10;
    }
};
