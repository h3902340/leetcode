using namespace std;


const int MOD = 1e9 + 7;
int add(int a, int b) {
    a += b;
    if (a >= MOD) {
        a -= MOD;
    }
    return a;
}
int val[4];
int dp[2][4];

class Solution {
   public:
    int alternatingXOR(vector<int>& nums, int target1, int target2) {
        int n = nums.size();
        int a = 0;
        val[0] = target1;
        val[1] = target1 ^ target2;
        val[2] = target2;
        val[3] = 0;
        for (int i = 0; i < 4; i++) {
            dp[0][i] = 0;
        }
        bool p = 0;
        bool q = 1;
        int res = 0;
        for (int i = 0; i < n; i++) {
            a ^= nums[i];
            if (a == val[0]) {
                dp[q][0] = 1 + dp[p][3];
            } else {
                dp[q][0] = 0;
            }
            for (int j = 1; j < 4; j++) {
                if (a == val[j]) {
                    dp[q][j] = dp[p][j - 1];
                } else {
                    dp[q][j] = 0;
                }
            }
            if (i == n - 1) {
                for (int j = 0; j < 4; j++) {
                    res = add(res, dp[q][j]);
                }
                return res;
            }
            for (int j = 0; j < 4; j++) {
                dp[q][j] = add(dp[q][j], dp[p][j]);
            }
            swap(p, q);
        }
        return res;
    }
};
