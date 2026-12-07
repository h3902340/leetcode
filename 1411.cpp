using namespace std;


#define ll long long
const int N = 5000;
const int MOD = 1e9 + 7;
int dp[2][N];
bool isInit = false;
int add(int a, int b) {
    a += b;
    if (a >= MOD) {
        a -= MOD;
    }
    return a;
}
void init() {
    dp[0][0] = 6;  // ABA: BAB,BCB,CAC,BAC,CAB
    dp[1][0] = 6;  // ABC: BAB,BCB,BCA,CAB
    for (int i = 1; i < N; i++) {
        int a = add(dp[0][i - 1], dp[1][i - 1]);
        a = add(a, a);
        dp[1][i] = a;
        dp[0][i] = add(a, dp[0][i - 1]);
        dp[0][i - 1] = add(dp[0][i - 1], dp[1][i - 1]);
    }
    dp[0][N - 1] = add(dp[0][N - 1], dp[1][N - 1]);
}

class Solution {
   public:
    int numOfWays(int n) {
        if (!isInit) {
            init();
            isInit = true;
        }
        return dp[0][n - 1];
    }
};
