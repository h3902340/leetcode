using namespace std;


#define ll long long
const int N = 100;
const int M = 100;
ll dp[N][M];
class Solution {
   public:
    long long minimumTotalDistance(vector<int>& robot,
                                   vector<vector<int>>& factory) {
        int n = robot.size();
        int m = factory.size();
        sort(begin(robot), end(robot));
        sort(begin(factory), end(factory));
        ll b = 0;
        for (int i = 0; i < n; i++) {
            if (i < factory[0][1]) {
                b += abs(factory[0][0] - robot[i]);
                dp[i][0] = b;
            } else {
                dp[i][0] = -1;
            }
            for (int j = 1; j < m; j++) {
                ll a = 0;
                dp[i][j] = -1;
                int cap = min(factory[j][1], i + 1);
                for (int k = 0; k <= cap; k++) {
                    ll pre = i < k ? 0 : dp[i - k][j - 1];
                    if (pre != -1) {
                        if (dp[i][j] == -1) {
                            dp[i][j] = pre + a;
                        } else {
                            dp[i][j] = min(dp[i][j], pre + a);
                        }
                    }
                    if (i >= k) {
                        a += abs(factory[j][0] - robot[i - k]);
                    }
                }
            }
        }
        return dp[n - 1][m - 1];
    }
};
