using namespace std;


#define ll long long
class Solution {
   public:
    int minTime(string s, vector<int>& order, int k) {
        int n = s.size();
        int l = 0;
        int r = n - 1;
        int res = n - 1;
        ll all = (ll)n * (n + 1) >> 1;
        if (all < k) {
            return -1;
        }
        if (all == k) {
            return n - 1;
        }
        while (l <= r) {
            int mid = (l + r) >> 1;
            vector<bool> tmp(n, false);
            for (int i = 0; i <= mid; i++) {
                tmp[order[i]] = true;
            }
            ll cnt = all;
            ll a = 0;
            int b = 1;
            for (int i = 0; i < n; i++) {
                if (tmp[i]) {
                    b = 1;
                } else {
                    a += b;
                    b++;
                }
            }
            cnt -= a;
            if (cnt < k) {
                l = mid + 1;
            } else {
                r = mid - 1;
                res = mid;
            }
        }
        return res;
    }
};
