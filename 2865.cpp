#include <vector>


using namespace std;


// same as 2866
#define ll long long
struct Data {
    int v;
    int cnt;
};
const int N = 1e5;
ll up[N];
ll down[N];
Data st[N];
class Solution {
   public:
    long long maximumSumOfHeights(vector<int>& maxHeights) {
        int n = maxHeights.size();
        int r = -1;
        ll sum = 0;
        for (int i = 0; i < n; i++) {
            int c = 1;
            while (r >= 0 && st[r].v > maxHeights[i]) {
                sum = sum - (ll)(st[r].v - maxHeights[i]) * st[r].cnt;
                c += st[r].cnt;
                r--;
            }
            st[++r] = {maxHeights[i], c};
            sum += maxHeights[i];
            up[i] = sum;
        }
        r = -1;
        sum = 0;
        for (int i = n - 1; i >= 0; i--) {
            int c = 1;
            while (r >= 0 && st[r].v > maxHeights[i]) {
                sum = sum - (ll)(st[r].v - maxHeights[i]) * st[r].cnt;
                c += st[r].cnt;
                r--;
            }
            st[++r] = {maxHeights[i], c};
            sum += maxHeights[i];
            down[i] = sum;
        }
        ll res = 0;
        for (int i = 0; i < n; i++) {
            ll a = up[i] + down[i] - maxHeights[i];
            if (res < a) {
                res = a;
            }
        }
        return res;
    }
};
