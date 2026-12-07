using namespace std;


const int N = 1e4;
int dp[N + 1];
int dg[5];
bool isInit = false;
void init() {
    dp[0] = 0;
    for (int i = 1; i <= N; i++) {
        int j = 0;
        int a = i;
        while (a > 0) {
            dg[j++] = a % 10;
            a /= 10;
        }
        bool ok = false;
        for (int k = 0; k < j; k++) {
            if (dg[k] == 3 || dg[k] == 4 || dg[k] == 7) {
                ok = false;
                break;
            }
            if (dg[k] == 2 || dg[k] == 5 || dg[k] == 6 || dg[k] == 9) {
                ok = true;
            }
        }
        dp[i] = ok + dp[i - 1];
    }
}
class Solution {
public:
    int rotatedDigits(int n) {
        if (!isInit) {
            init();
            isInit = true;
        }
        return dp[n];
    }
};
