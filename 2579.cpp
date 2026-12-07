#include <vector>


using namespace std;


const int N = 1e5;
long long dp[N + 1];
bool isInit = false;
static void init() {
    if (isInit) return;
    dp[1] = 1;
    for (int i = 2; i <= N; i++) {
        dp[i] = dp[i - 1] + (i - 1) * 4;
    }
    isInit = true;
}

class Solution {
   public:
    long long coloredCells(int n) {
        init();
        return dp[n];
    }
};
