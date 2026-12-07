using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
class Solution {
   public:
    int kConcatenationMaxSum(vector<int>& arr, int k) {
        int n = arr.size();
        ll a = 0;
        ll b = 0;
        ll s = 0;
        for (int i = 0; i < n; i++) {
            b = max(b + arr[i], (ll)arr[i]);
            a = max(a, b);
            s += arr[i];
        }
        if (k == 1) {
            return a;
        }
        for (int i = 0; i < n; i++) {
            b = max(b + arr[i], (ll)arr[i]);
            a = max(a, b);
        }
        if (s > 0) {
            return (a + s * (k - 2)) % MOD;
        }
        return a % MOD;
    }
};
