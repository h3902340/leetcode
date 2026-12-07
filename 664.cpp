#include <vector>


using namespace std;


const int N = 100;
int dp[N][N];
class Solution {
   public:
    int strangePrinter(string s) {
        int n = s.size();
        for (int i = 0; i < n; i++) {
            dp[i][i] = 1;
        }
        for (int l = 1; l < n; l++) {
            for (int i = 0; i + l < n; i++) {
                int a = 1 + dp[i + 1][i + l];
                for (int j = i + 1; j <= i + l; j++) {
                    if (s[i] == s[j]) {
                        // if a.....a, then printing "a" from start to end is
                        // optimal
                        int b = dp[i][j - 1];
                        if (j + 1 <= i + l) {
                            b += dp[j + 1][i + l];
                        }
                        if (a > b) {
                            a = b;
                        }
                    }
                }
                dp[i][i + l] = a;
            }
        }
        return dp[0][n - 1];
    }
};
