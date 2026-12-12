using namespace std;


const int C = 26;
bool isInit = false;
const int K = 500;
char dp[K + 1];
static void init() {
    if (isInit) return;
    dp[1] = 'a';
    int m = 1;
    int i = 2;
    while (i <= K) {
        int cap = min(m << 1, K);
        for (; i <= cap; i++) {
            dp[i] = dp[i - m] + 1;
            if (dp[i] > 'z') {
                dp[i] -= C;
            }
        }
        m <<= 1;
    }
    isInit = true;
}

class Solution {
   public:
    char kthCharacter(int k) {
        init();
        return dp[k];
    }
};
