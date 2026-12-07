#include <vector>


using namespace std;


const int M = 100;
int dp[M + 1][M + 1];
class Solution {
   public:
    int minCost(int n, vector<int>& cuts) {
        int m = cuts.size();
        cuts.push_back(0);
        cuts.push_back(n);
        sort(cuts.begin(), cuts.end());
        for (int i = 1; i <= m; i++) {
            dp[i][i] = cuts[i + 1] - cuts[i - 1];
        }
        for (int l = 1; l <= m; l++) {
            for (int i = 1; i + l <= m; i++) {
                dp[i][i + l] = INT32_MAX;
                for (int j = i; j <= i + l; j++) {
                    int a = cuts[i + l + 1] - cuts[i - 1];
                    if (i <= j - 1) {
                        a += dp[i][j - 1];
                    }
                    if (j + 1 <= i + l) {
                        a += dp[j + 1][i + l];
                    }
                    if (dp[i][i + l] > a) {
                        dp[i][i + l] = a;
                    }
                }
            }
        }
        return dp[1][m];
    }
};
