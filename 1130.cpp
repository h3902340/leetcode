using namespace std;


#define lg2(n) (31 - __builtin_clz(n))
const int N = 40;
const int LGN = 6;
int dp[N][N];
int rmq[N][LGN];
class Solution {
   public:
    int mctFromLeafValues(vector<int>& arr) {
        int n = arr.size();
        int lgn = lg2(n);
        for (int i = 0; i < n; i++) {
            dp[i][i] = 0;
            rmq[i][0] = arr[i];
        }
        int k = 1;
        for (int l = 1; l <= lgn; l++) {
            int cap = n - (k << 1) + 1;
            for (int i = 0; i < cap; i++) {
                rmq[i][l] = max(rmq[i][l - 1], rmq[i + k][l - 1]);
            }
            k <<= 1;
        }
        for (int l = 1; l < n; l++) {
            for (int i = 0; i + l < n; i++) {
                int a = INT32_MAX;
                for (int j = i; j < i + l; j++) {
                    int prod = findMax(i, j) * findMax(j + 1, i + l);
                    int b = prod + dp[i][j] + dp[j + 1][i + l];
                    if (a > b) {
                        a = b;
                    }
                }
                dp[i][i + l] = a;
            }
        }
        return dp[0][n - 1];
    }
    int findMax(int i, int j) {
        int k = lg2(j - i + 1);
        return max(rmq[i][k], rmq[j - (1 << k) + 1][k]);
    }
};
