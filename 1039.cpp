using namespace std;


const int N = 50;
int dp[N - 1][N];

class Solution {
   public:
    int minScoreTriangulation(vector<int>& v) {
        int n = v.size();
        int t = n - 1;
        for (int i = 1; i < t; i++) {
            for (int j = 0; j < n; j++) {
                dp[i][j] = INT32_MAX;
                int a = i + 1;
                for (int k = 1; k < a; k++) {
                    int b = dp[k - 1][j] +
                            v[j] * v[(j + k) % n] * v[(j + a) % n] +
                            dp[i - k][(j + k) % n];
                    if (dp[i][j] > b) {
                        dp[i][j] = b;
                    }
                }
            }
        }
        return dp[t - 1][0];
    }
};
