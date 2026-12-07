using namespace std;


const int K = 1e4;
double dp[K];

class Solution {
   public:
    double new21Game(int n, int k, int maxPts) {
        if (k == 0) {
            return 1;
        }
        dp[0] = 1;
        for (int i = 1; i < k; i++) {
            int cap = min(i, maxPts);
            dp[i] = dp[i - 1];
            int l = i - cap;
            if (l > 0) {
                dp[i] -= dp[l - 1];
            }
            dp[i] /= maxPts;
            dp[i] += dp[i - 1];
        }
        for (int i = k - 1; i > 0; i--) {
            dp[i] -= dp[i - 1];
        }
        double res = 0;
        int lo = max(0, k - maxPts);
        for (int i = lo; i < k; i++) {
            int cap = min(i + maxPts, n);
            res += dp[i] * (cap - k + 1);
        }
        res /= maxPts;
        return res;
    }
};
