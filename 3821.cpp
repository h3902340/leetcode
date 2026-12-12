using namespace std;


#define ll long long
const int D = 50;
ll dp[D][D + 1];
bool isInit = false;
void init() {
    dp[0][1] = 1;
    for (int i = 0; i < D; i++) {
        dp[i][0] = 1;
    }
    for (int i = 1; i < D; i++) {
        for (int j = 1; j <= i + 1; j++) {
            dp[i][j] = dp[i - 1][j] + dp[i - 1][j - 1];
        }
    }
}
class Solution {
   public:
    long long nthSmallest(long long n, int k) {
        if (!isInit) {
            init();
            isInit = true;
        }
        ll res = 0;
        while (k > 0) {
            int i = 0;
            while (n > dp[i][k]) {
                i++;
            }
            res |= (1LL << i);
            if (i == 0) {
                break;
            }
            n -= dp[i - 1][k];
            k--;
        }
        return res;
    }
};
