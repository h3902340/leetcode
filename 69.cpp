using namespace std;


#define lg2(n) (32 - __builtin_clz(n))
class Solution {
   public:
    int mySqrt(int x) {
        if (x == 0) {
            return 0;
        }
        int l = 0;
        int b = lg2(x);
        int r = min(46340, 1 << ((b >> 1) + (b & 1)));
        int mx = 0;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (mid * mid > x) {
                r = mid - 1;
            } else {
                mx = mid;
                l = mid + 1;
            }
        }
        return mx;
    }
};
