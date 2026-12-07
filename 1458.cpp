using namespace std;


const int M = 500;
int dp[2][M];

class Solution {
   public:
    int maxDotProduct(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size();
        int n = nums2.size();
        dp[0][0] = nums1[0] * nums2[0];
        for (int i = 1; i < m; i++) {
            dp[0][i] = max(dp[0][i - 1], nums1[i] * nums2[0]);
        }
        bool p = 1;
        bool q = 0;
        for (int j = 1; j < n; j++) {
            dp[p][0] = max(dp[q][0], nums1[0] * nums2[j]);
            for (int i = 1; i < m; i++) {
                dp[p][i] = nums1[i] * nums2[j];
                if (dp[q][i - 1] > 0) {
                    dp[p][i] += dp[q][i - 1];
                }
                dp[p][i] = max(dp[p][i], dp[p][i - 1]);
                dp[p][i] = max(dp[p][i], dp[q][i]);
            }
            swap(p, q);
        }
        return dp[q][m - 1];
    }
};
