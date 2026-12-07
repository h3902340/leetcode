using namespace std;


const int MOD = 1e9 + 7;
const int ZERO = 1000;
const int ONE = 1000;
int dp[ZERO + 1][ONE + 1][2];
int add(int a, int b) {
    a += b;
    if (a >= MOD) {
        a -= MOD;
    }
    return a;
}
int sub(int a, int b) {
    a -= b;
    if (a < 0) {
        a += MOD;
    }
    return a;
}

class Solution {
   public:
    int numberOfStableArrays(int zero, int one, int limit) {
        for (int i = zero; i > min(limit, zero); i--) {
            dp[i][0][0] = 0;
        }
        for (int i = min(limit, zero); i >= 1; i--) {
            dp[i][0][0] = 1;
        }
        for (int j = one; j > min(limit, one); j--) {
            dp[0][j][1] = 0;
        }
        for (int j = min(limit, one); j >= 1; j--) {
            dp[0][j][1] = 1;
        }
        for (int i = 1; i <= zero; i++) {
            for (int j = 1; j <= one; j++) {
                dp[i][j][0] = add(dp[i - 1][j][0], dp[i - 1][j][1]);
                dp[i][j][1] = add(dp[i][j - 1][0], dp[i][j - 1][1]);
                if (i - limit - 1 >= 0) {
                    dp[i][j][0] = sub(dp[i][j][0], dp[i - limit - 1][j][1]);
                }
                if (j - limit - 1 >= 0) {
                    dp[i][j][1] = sub(dp[i][j][1], dp[i][j - limit - 1][0]);
                }
            }
        }
        return add(dp[zero][one][0], dp[zero][one][1]);
    }
};
