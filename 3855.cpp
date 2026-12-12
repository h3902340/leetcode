using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
int mul(int a, int b) { return (ll)a * b % MOD; }
int pow(int a, int b) {
    if (a == 0) return 0;
    if (a == 1) return 1;
    if (b == 0) return 1;
    if (b & 1) {
        int temp = pow(a, b - 1);
        return mul(a, temp);
    }
    int temp = pow(a, b >> 1);
    return mul(temp, temp);
}
int inv(int a) { return pow(a, MOD - 2); }
int sub(int a, int b) {
    a -= b;
    if (a < 0) {
        a += MOD;
    }
    return a;
}

class Solution {
   public:
    int sumOfNumbers(int l, int r, int k) {
        int x = l + r;
        int y = r - l + 1;
        return mul(mul(mul(x, mul(sub(pow(10, k), 1), inv(9))), pow(y, k)),
                   inv(2));
    }
};
