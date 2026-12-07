using namespace std;


bool le(vector<string>& strs, int n, int a, int b) {
    for (int i = 0; i < n; i++) {
        if (strs[i][a] > strs[i][b]) {
            return false;
        }
    }
    return true;
}

const int M = 100;
int dp[M];

class Solution {
   public:
    int minDeletionSize(vector<string>& strs) {
        int n = strs.size();
        int m = strs[0].size();
        for (int i = 0; i < m; i++) {
            dp[i] = 1;
        }
        for (int i = 1; i < m; i++) {
            for (int j = i - 1; j >= 0; j--) {
                if (le(strs, n, j, i)) {
                    dp[i] = max(dp[i], dp[j] + 1);
                }
            }
        }
        int res = 0;
        for (int i = 0; i < m; i++) {
            res = max(res, dp[i]);
        }
        return m - res;
    }
};
