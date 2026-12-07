#include <vector>


using namespace std;


const int N = 45;
int dp[N + 1];
bool isInit = false;
static void init() {
    if (isInit) return;
    dp[0] = 1;
    dp[1] = 1;
    for (int i = 2; i <= N; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }
    isInit = true;
}

class Solution {
   public:
    int climbStairs(int n) {
        init();
        return dp[n];
    }
};
