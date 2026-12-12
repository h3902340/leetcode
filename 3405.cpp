#include <vector>


using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
const int N = 1e5;
int fac[N + 1];
int ifac[N + 1];
bool isInit = false;
int powMod(int a, int b, int m) {
    if (a == 0) return 0;
    if (a == 1) return a % m;
    if (b == 0) return 1;
    if (b & 1) {
        long temp = powMod(a, b - 1, m);
        return (a * temp) % m;
    }
    long temp = powMod(a, b >> 1, m);
    return (temp * temp) % m;
}
static void init() {
    if (isInit) return;
    fac[0] = 1;
    for (int i = 1; i <= N; i++) {
        fac[i] = (ll)fac[i - 1] * i % MOD;
    }
    ifac[N] = powMod(fac[N], MOD - 2, MOD);
    for (int i = N; i >= 1; i--) {
        ifac[i - 1] = (ll)ifac[i] * i % MOD;
    }
    isInit = true;
}

class Solution {
   public:
    int countGoodArrays(int n, int m, int k) {
        init();
        int a = m;
        if (n - k - 1 > 0) {
            a = mul(a, powMod(m - 1, n - k - 1, MOD));
        }
        int b = mul(fac[n - 1], mul(ifac[k], ifac[n - 1 - k]));
        return mul(a, b);
    }
    int mul(int a, int b) { return (ll)a * b % MOD; }
};
