#include <string>
#include <vector>
using namespace std;
#define ll long long
class Solution {
   public:
    int nthUglyNumber(int n, int a, int b, int c) {
        ll ab = lcm(a, b);
        ll ac = lcm(a, c);
        ll bc = lcm(b, c);
        ll abc = lcm(ab, c);
        int l = 1;
        int r = 2e9;
        int res = l;
        while (l <= r) {
            ll m = l + (r - l) / 2;
            ll v = m / a + m / b + m / c - m / ab - m / ac - m / bc + m / abc;
            if (v > n) {
                r = m - 1;
            } else if (v < n) {
                l = m + 1;
            } else {
                r = m - 1;
                res = m;
            }
        }
        return res;
    }
    ll lcm(ll a, ll b) { return a / gcd(a, b) * b; }
    ll gcd(ll a, ll b) {
        while (b) {
            ll t = a % b;
            a = b;
            b = t;
        }
        return a;
    }
};
