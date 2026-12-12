using namespace std;


const int MOD = 1e9 + 7;
int dp[2][3];
class Solution {
   public:
    int countStableSubsequences(vector<int>& nums) {
        int n = nums.size();
        for (int j = 0; j < 2; j++) {
            dp[j][0] = 1;
            for (int k = 1; k < 3; k++) {
                dp[j][k] = 0;
            }
        }
        for (int i = 0; i < n; i++) {
            int parity = nums[i] & 1;
            for (int k = 2; k >= 1; k--) {
                add(dp[parity][k], dp[parity][k - 1]);
                add(dp[parity][1], dp[!parity][k]);
            }
        }
        int res = 0;
        for (int j = 0; j < 2; j++) {
            for (int k = 2; k >= 1; k--) {
                add(res, dp[j][k]);
            }
        }
        return res;
    }
    void add(int& a, int b) {
        a += b;
        if (a >= MOD) {
            a -= MOD;
        }
    }
};
