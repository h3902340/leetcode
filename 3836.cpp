using namespace std;


#define ll long long
const int N = 100;
const int M = 100;
const int K = 100;
ll dp[N][M][K];

class Solution {
   public:
    long long maxScore(vector<int>& nums1, vector<int>& nums2, int k) {
        int n = nums1.size();
        int m = nums2.size();
        for (int i = n - 1; i >= 0; i--) {
            for (int j = m - 1; j >= 0; j--) {
                dp[i][j][0] = (ll)nums1[i] * nums2[j];
                for (int l = 1; l < k; l++) {
                    if (min(n - i - 1, m - j - 1) > l - 1) {
                        dp[i][j][l] = dp[i][j][0] + dp[i + 1][j + 1][l - 1];
                    }
                    if (min(n - i - 1, m - j) > l) {
                        dp[i][j][l] = max(dp[i][j][l], dp[i + 1][j][l]);
                    }
                    if (min(n - i, m - j - 1) > l) {
                        dp[i][j][l] = max(dp[i][j][l], dp[i][j + 1][l]);
                    }
                }
                if (i + 1 < n) {
                    dp[i][j][0] = max(dp[i][j][0], dp[i + 1][j][0]);
                }
                if (j + 1 < m) {
                    dp[i][j][0] = max(dp[i][j][0], dp[i][j + 1][0]);
                }
            }
        }
        return dp[0][0][k - 1];
    }
};
