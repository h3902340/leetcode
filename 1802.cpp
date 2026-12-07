#include <vector>


using namespace std;


#define ll long long
class Solution {
   public:
    int maxValue(int n, int index, int maxSum) {
        int res = 1;
        int l = 1;
        int r = maxSum;
        int end = n - index - 1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            ll c = (ll)mid * mid;
            if (mid > index) {
                c -= (ll)(mid - index) * (mid - index - 1) >> 1;
            } else {
                c += index - mid + 1;
            }
            if (mid > end) {
                c -= (ll)(mid - end) * (mid - end - 1) >> 1;
            } else {
                c += end - mid + 1;
            }
            if (c > maxSum) {
                r = mid - 1;
            } else {
                l = mid + 1;
                res = mid;
            }
        }
        return res;
    }
};
