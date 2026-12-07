using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
const int N = 1e5;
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
int add(int a, int b) { return (a + b) % MOD; }
int sub(int a, int b) { return (a - b + MOD) % MOD; }
int seq[N];

class Fancy {
   public:
    int i;
    int a;
    int a_inv;
    int b;
    Fancy() {
        i = 0;
        a = 1;
        a_inv = 1;
        b = 0;
    }

    void append(int val) { seq[i++] = mul(sub(val, b), a_inv); }

    void addAll(int inc) { b = add(b, inc); }

    void multAll(int m) {
        a = mul(a, m);
        a_inv = mul(a_inv, inv(m));
        b = mul(b, m);
    }

    int getIndex(int idx) {
        if (idx >= i) {
            return -1;
        }
        return add(mul(a, seq[idx]), b);
    }
};
