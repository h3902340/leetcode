using namespace std;


const int MOD = 1e9 + 7;
const int N = 300;
const int X = 5;
int dp[N + 1][X + 1];
bool isInit = false;
int add(int a, int b) {
    a += b;
    if (a >= MOD) {
        a -= MOD;
    }
    return a;
}
static void init() {
    for (int j = 1; j <= X; j++) {
        dp[0][j] = 1;
        for (int i = 1; i <= N; i++) {
            dp[i][j] = 0;
        }
    }
    for (int k = 1; k <= N; k++) {
        int a = 1;
        for (int j = 1; j <= X; j++) {
            a *= k;
            if (a > N) {
                break;
            }
            for (int i = N; i >= a; i--) {
                dp[i][j] = add(dp[i][j], dp[i - a][j]);
            }
        }
    }
    isInit = true;
}

class Solution {
   public:
    int numberOfWays(int n, int x) {
        if (!isInit) {
            init();
        }
        return dp[n][x];
    }
};
