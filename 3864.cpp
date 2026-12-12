using namespace std;


#define ll long long
class Solution {
   public:
    long long minCost(string s, int encCost, int flatCost) {
        int n = s.size();
        return f(s, encCost, flatCost, 0, n);
    }
    ll f(string& s, int encCost, int flatCost, int l, int r) {
        ll a = flatCost;
        int x = 0;
        for (int i = l; i < r; i++) {
            if (s[i] == '1') {
                x++;
            }
        }
        if (x == 0) {
            return a;
        }
        a = (ll)(r - l) * x * encCost;
        if ((r - l) & 1) {
            return a;
        }
        int mid = (l + r) >> 1;
        ll b = f(s, encCost, flatCost, l, mid);
        ll c = f(s, encCost, flatCost, mid, r);
        return min(a, b + c);
    }
};
