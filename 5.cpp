#include <vector>


using namespace std;


const int N = 1e3;
const int ODDITY = 2;
bool dp[N][ODDITY];

class Solution {
   public:
    string longestPalindrome(string s) {
        int n = s.size();
        int imax = 0;
        int lmax = 0;
        for (int i = 0; i < n; i++) {
            dp[i][0] = true;
            if (i + 1 < n) {
                if (s[i] == s[i + 1]) {
                    dp[i][1] = true;
                    imax = i;
                    lmax = 1;
                } else {
                    dp[i][1] = false;
                }
            }
        }
        bool flags[ODDITY]{false};
        bool oddity = false;
        for (int l = 2; l < n; l++) {
            if (flags[0] && flags[1]) break;
            if (flags[oddity]) {
                oddity = !oddity;
                continue;
            }
            bool allFalse = true;
            for (int i = 0; i + l < n; i++) {
                if (s[i] == s[i + l] && dp[i + 1][oddity]) {
                    dp[i][oddity] = true;
                    imax = i;
                    lmax = l;
                    allFalse = false;
                } else {
                    dp[i][oddity] = false;
                }
            }
            if (allFalse) {
                flags[oddity] = true;
            }
            oddity = !oddity;
        }
        return s.substr(imax, lmax + 1);
    }
};
