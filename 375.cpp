#include <vector>


using namespace std;


const int N = 200;
int dp[N + 1][N + 1];
bool isInit = false;
static void init() {
    for (int i = 0; i <= N; i++) {
        for (int j = 0; j <= N; j++) {
            dp[i][j] = INT32_MAX;
        }
    }
    for (int i = 1; i < N; i++) {
        dp[i][i] = 0;
        dp[i][i + 1] = i;
    }
    dp[N][N] = 0;
    for (int l = 2; l <= N; l++) {
        for (int i = 1; i + l <= N; i++) {
            for (int j = i + 1; j <= i + l - 1; j++) {
                int a = j + max(dp[i][j - 1], dp[j + 1][i + l]);
                if (dp[i][i + l] > a) {
                    dp[i][i + l] = a;
                }
            }
        }
    }
}
class Solution {
   public:
    int getMoneyAmount(int n) {
        if (!isInit) {
            init();
            isInit = true;
        }
        return dp[1][n];
    }
};
