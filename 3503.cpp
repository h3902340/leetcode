#include <vector>


using namespace std;


// TODO: use Manacher's algo.
const int NMAX = 30;
int maxSubStr[NMAX];
int sPal[NMAX];
int tPal[NMAX];
bool dp[NMAX][NMAX];

class Solution {
   public:
    int longestPalindrome(string s, string t) {
        reverse(t.begin(), t.end());
        int n = s.size();
        int m = t.size();
        calcPal(s, n, sPal);
        calcPal(t, m, tPal);
        int res = 0;
        for (int j = 0; j < m; j++) {
            int tmp = 2;
            if (s[0] == t[j]) {
                maxSubStr[j] = 1;
                if (1 < n && j + 1 < m) {
                    tmp += max(sPal[1], tPal[j + 1]);
                } else if (1 < n) {
                    tmp += sPal[1];
                } else if (j + 1 < m) {
                    tmp += tPal[j + 1];
                }
            } else {
                maxSubStr[j] = 0;
                tmp = max(sPal[0], tPal[j]);
            }
            if (res < tmp) {
                res = tmp;
            }
        }
        for (int i = 1; i < n; i++) {
            int tmp = 0;
            for (int j = m - 1; j >= 1; j--) {
                if (s[i] == t[j]) {
                    maxSubStr[j] = maxSubStr[j - 1] + 1;
                    tmp = maxSubStr[j] * 2;
                    if (i + 1 < n && j + 1 < m) {
                        tmp += max(sPal[i + 1], tPal[j + 1]);
                    } else if (i + 1 < n) {
                        tmp += sPal[i + 1];
                    } else if (j + 1 < m) {
                        tmp += tPal[j + 1];
                    }
                } else {
                    maxSubStr[j] = 0;
                    tmp = max(sPal[i], tPal[j]);
                }
                if (res < tmp) {
                    res = tmp;
                }
            }
            tmp = 2;
            if (s[i] == t[0]) {
                maxSubStr[0] = 1;
                if (i + 1 < n && 1 < m) {
                    tmp += max(sPal[i + 1], tPal[1]);
                } else if (i + 1 < n) {
                    tmp += sPal[i + 1];
                } else if (1 < m) {
                    tmp += tPal[1];
                }
            } else {
                maxSubStr[0] = 0;
                tmp = max(sPal[i], tPal[0]);
            }
            if (res < tmp) {
                res = tmp;
            }
        }
        return res;
    }

   private:
    void calcPal(string s, int n, int pal[NMAX]) {
        for (int i = 0; i < n; i++) {
            dp[i][i] = 1;
        }
        for (int i = 1; i < n; i++) {
            if (s[i - 1] == s[i]) {
                dp[i - 1][i] = 1;
            } else {
                dp[i - 1][i] = 0;
            }
        }
        for (int len = 3; len <= n; len++) {
            for (int i = 0; i <= n - len; i++) {
                int j = i + len - 1;
                if (s[i] == s[j]) {
                    dp[i][j] = dp[i + 1][j - 1];
                } else {
                    dp[i][j] = 0;
                }
            }
        }
        for (int i = 0; i < n; i++) {
            int maxj = 0;
            for (int j = i; j < n; j++) {
                if (dp[i][j]) {
                    maxj = j;
                }
            }
            pal[i] = maxj - i + 1;
        }
    }
};
