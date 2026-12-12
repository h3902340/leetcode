using namespace std;


#define ll long long
const int N = 1e5;
const int MOD = 1e9 + 7;
int f[N];
int finv[N];
bool isInit = false;
int add(int a, int b) { return (a + b) % MOD; }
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
int C(int a, int b) {
    int res = mul(f[a], finv[b]);
    res = mul(res, finv[a - b]);
    return res;
}
void init() {
    f[0] = 1;
    finv[0] = 1;
    for (int i = 1; i < N; i++) {
        f[i] = mul(i, f[i - 1]);
        finv[i] = inv(f[i]);
    }
}
class Solution {
   public:
    int countVisiblePeople(int n, int pos, int k) {
        if (!isInit) {
            init();
            isInit = true;
        }
        int res = C(n - 1, k);
        res = add(res, res);
        return res;
    }
};
