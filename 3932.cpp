using namespace std;


#define ll long long

ll fastPowInternal(int a, int b, ll v) {
    if (b == 0) return v;
    if (b & 1) {
        return fastPowInternal(a, b - 1, v * a);
    }
    return fastPowInternal(a * a, b >> 1, v);
}
ll fastPow(int a, int b) { return fastPowInternal(a, b, 1); }

class Solution {
   public:
    int countKthRoots(int l, int r, int k) {
        if (k == 1) {
            return r - l + 1;
        }
        int res = 0;
        int x = 0;
        ll y = 0;
        while (y <= r) {
            if (y >= l) {
                res++;
            }
            x++;
            y = fastPow(x, k);
        }
        return res;
    }
};
