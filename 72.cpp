using namespace std;


const int N = 500;
int dp[2][N + 1];
class Solution {
   public:
    int minDistance(string word1, string word2) {
        int m = word1.size();
        int n = word2.size();
        for (int j = 0; j <= n; j++) {
            dp[0][j] = j;
        }
        int p = 0;
        int q = 1;
        for (int i = 1; i <= m; i++) {
            dp[q][0] = i;
            for (int j = 1; j <= n; j++) {
                int d = word1[i - 1] != word2[j - 1];
                dp[q][j] =
                    min({dp[p][j - 1] + d, dp[p][j] + 1, dp[q][j - 1] + 1});
            }
            swap(p, q);
        }
        return dp[p][n];
    }
};
