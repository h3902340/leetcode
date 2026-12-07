#include <vector>


using namespace std;


const int N = 1e5;
int dp[N + 1];
bool isInit = false;
static void init() {
    if (isInit) return;
    dp[0] = 0;
    for (int i = 1; i <= N; i++) {
        dp[i] = 0;
        int j = 1;
        int j2 = 1;
        while (j2 <= i) {
            if (dp[i - j2] == 0) {
                dp[i] = 1;
                break;
            }
            j++;
            j2 = j * j;
        }
    }
    isInit = true;
}
class Solution {
   public:
    bool winnerSquareGame(int n) {
        init();
        return dp[n];
    }
};
