#include <vector>


using namespace std;


const int NMAX = 50;
const int KMAX = 10;
int dp[NMAX][KMAX + 1][KMAX + 1];

class Solution {
   public:
    int minTravelTime(int l, int n, int k, vector<int>& position,
                      vector<int>& time) {
        dp[0][0][0] = 0;
        for (int i = 1; i < n; i++) {
            dp[i][0][0] =
                time[i - 1] * (position[i] - position[i - 1]) + dp[i - 1][0][0];
        }
        for (int i = 1; i < n; i++) {
            time[i] += time[i - 1];
        }
        for (int i = 2; i < n; i++) {
            int maxDel = min(i - 1, k);
            for (int j = 1; j <= maxDel; j++) {
                if (i - j < 2) {
                    dp[i][j][j] = time[0] * (position[i] - position[0]);
                    continue;
                }
                for (int x = 0; x <= j; x++) {
                    if (i - j < 3) {
                        dp[i][j][x] =
                            time[0] * (position[i - x - 1] - position[0]) +
                            (time[i - x - 1] - time[0]) *
                                (position[i] - position[i - x - 1]);
                        continue;
                    }
                    int min = INT32_MAX;
                    for (int y = 0; y <= j - x; y++) {
                        int tmp = dp[i - x - 1][j - x][y] +
                                  (time[i - x - 1] - time[i - x - 2 - y]) *
                                      (position[i] - position[i - x - 1]);
                        if (min > tmp) {
                            min = tmp;
                        }
                    }
                    dp[i][j][x] = min;
                }
            }
        }
        int min = INT32_MAX;
        if (n - 1 - k < 2) {
            return dp[n - 1][k][k];
        }
        for (int i = 0; i <= k; i++) {
            if (min > dp[n - 1][k][i]) {
                min = dp[n - 1][k][i];
            }
        }
        return min;
    }
};
