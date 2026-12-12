using namespace std;


#define ll long long
const int D = 8;
ll dp[D + 1][D * 9 + 1];
int digit[D << 1];
bool isInit = false;
void init() {
    for (int i = 0; i <= D; i++) {
        for (int j = 0; j <= D * 9; j++) {
            dp[i][j] = 0;
        }
    }
    dp[0][0] = 1;
    for (int i = 1; i <= D; i++) {
        for (int j = 0; j <= i * 9; j++) {
            for (int k = 0; k <= 9; k++) {
                if (k > j) {
                    break;
                }
                dp[i][j] += dp[i - 1][j - k];
            }
        }
    }
}
class Solution {
   public:
    long long countBalanced(long long low, long long high) {
        if (!isInit) {
            init();
            isInit = true;
        }
        return f(high) - f(low - 1);
    }
    ll f(ll n) {
        if (n == 0) {
            return 1;
        }
        int d = 0;
        while (n > 0) {
            int r = n % 10;
            digit[d++] = r;
            n /= 10;
        }
        d--;
        ll res = 0;
        int x = 0;
        int y = 0;
        for (int j = d; j >= 0; j--) {
            int h = j >> 1;
            int s = h * 9;
            for (int i = 0; i < digit[j]; i++) {
                for (int k = max(0, y - x - i); k <= s; k++) {
                    int a = k + x + i;
                    if (j & 1) {
                        res += dp[h][k] * dp[h + 1][a - y];
                    } else {
                        res += dp[h][k] * dp[h][a - y];
                    }
                }
            }
            x += digit[j];
            swap(x, y);
        }
        if (x == y) {
            res++;
        }
        return res;
    }
};
