#include <vector>


using namespace std;


const int N = 2000;
bool dp[N][N];
class Solution {
   public:
    bool checkPartitioning(string s) {
        int n = s.size();
        dp[0][0] = true;
        for (int i = 1; i < n; i++) {
            dp[i][i] = true;
            dp[i - 1][i] = s[i - 1] == s[i];
        }
        for (int l = 2; l < n; l++) {
            for (int i = 0; i + l < n; i++) {
                dp[i][i + l] = s[i] == s[i + l] && dp[i + 1][i + l - 1];
            }
        }
        for (int i = 0; i < n - 2; i++) {
            for (int j = n - 1; j > i + 1; j--) {
                if (dp[0][i] && dp[i + 1][j - 1] && dp[j][n - 1]) {
                    return true;
                }
            }
        }
        return false;
    }
};
