#include <vector>


using namespace std;


const int N = 2000;
bool dp[N][N];
int memo[N];
class Solution {
   public:
    int minCut(string s) {
        int n = s.size();
        memo[0] = -1;
        dp[0][0] = true;
        for (int i = 1; i < n; i++) {
            memo[i] = -1;
            dp[i][i] = true;
            if (s[i - 1] == s[i]) {
                dp[i - 1][i] = true;
            } else {
                dp[i - 1][i] = false;
            }
        }
        for (int l = 2; l < n; l++) {
            for (int i = 0; i + l < n; i++) {
                if (dp[i + 1][i + l - 1] && s[i] == s[i + l]) {
                    dp[i][i + l] = true;
                } else {
                    dp[i][i + l] = false;
                }
            }
        }
        return dfs(0, n);
    }
    int dfs(int i, int n) {
        if (i == n) {
            return 0;
        }
        if (dp[i][n - 1]) {
            return 0;
        }
        if (memo[i] != -1) {
            return memo[i];
        }
        int res = n - 1;
        for (int j = i; j < n; j++) {
            if (dp[i][j]) {
                int a = 1 + dfs(j + 1, n);
                if (res > a) {
                    res = a;
                }
            }
        }
        memo[i] = res;
        return res;
    }
};
