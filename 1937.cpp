using namespace std;


#define ll long long
const int N = 1e5;
ll dp[2][N];
ll pre[N];
ll suf[N];
class Solution {
   public:
    long long maxPoints(vector<vector<int>>& points) {
        int m = points.size();
        int n = points[0].size();
        for (int j = 0; j < n; j++) {
            dp[0][j] = points[0][j];
        }
        int p = 0;
        int q = 1;
        for (int i = 1; i < m; i++) {
            for (int j = 0; j < n; j++) {
                pre[j] = dp[p][j] - (n - 1 - j);
                suf[j] = dp[p][j] - j;
            }
            for (int j = 1; j < n; j++) {
                pre[j] = max(pre[j], pre[j - 1]);
                suf[n - 1 - j] = max(suf[n - 1 - j], suf[n - j]);
            }
            for (int j = 0; j < n; j++) {
                dp[q][j] = points[i][j] + max(pre[j] + (n - 1 - j), suf[j] + j);
            }
            swap(p, q);
        }
        ll res = 0;
        for (int j = 0; j < n; j++) {
            res = max(res, dp[p][j]);
        }
        return res;
    }
};
