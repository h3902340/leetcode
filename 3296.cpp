using namespace std;


#define ll long long
class Solution {
   public:
    long long minNumberOfSeconds(int mountainHeight, vector<int>& workerTimes) {
        int n = workerTimes.size();
        ll l = INT32_MAX;
        for (int i = 0; i < n; i++) {
            l = min(l, (ll)workerTimes[i]);
        }
        ll r = l * mountainHeight * (mountainHeight + 1) >> 1;
        ll res = 0;
        while (l <= r) {
            ll mid = (l + r) >> 1;
            ll cnt = 0;
            for (int i = 0; i < n; i++) {
                cnt += (-1 + sqrt(1.0 + (mid / workerTimes[i] << 3))) / 2;
            }
            if (cnt < mountainHeight) {
                l = mid + 1;
            } else {
                res = mid;
                r = mid - 1;
            }
        }
        return res;
    }
};
