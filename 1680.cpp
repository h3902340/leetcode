using namespace std;


#define ll long long
#define lg2(x) (32 - __builtin_clz(x))
const int N = 1e5;
const int U = lg2(N);
const int MOD = 1e9 + 7;
int dp[U];
bool isInit = false;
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
int add(int a, int b) {
    a += b;
    if (a >= MOD) {
        a -= MOD;
    }
    return a;
}
int calc(int r, int x, int y) {
    return add(mul(inv(r - 1), sub(mul(x - y, pow(r, y + 1)), x)),
               mul(inv(mul(r - 1, r - 1)), sub(pow(r, y + 1), r)));
}
void init() {
    int r = 2;
    int x = r - 1;
    int y = (r >> 1) - 1;
    dp[1] = 1;
    for (int i = 2; i < U; i++) {
        y = r - 1;
        r <<= 1;
        x = r - 1;
        dp[i] = add(mul(dp[i - 1], pow(2, mul(i, y + 1))), calc(r, x, y));
    }
}

class Solution {
   public:
    int concatenatedBinary(int n) {
        if (!isInit) {
            init();
            isInit = true;
        }
        int b = lg2(n);
        int r = pow(2, b);
        int x = n;
        int y = n - (r >> 1);
        return add(mul(dp[b - 1], pow(2, mul(b, y + 1))), calc(r, x, y));
    }
};
