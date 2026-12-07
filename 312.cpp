using namespace std;


const int N = 300;
int dp[N + 1][N];
int arr[N + 2];
class Solution {
   public:
    int maxCoins(vector<int>& nums) {
        int n = nums.size();
        arr[0] = 1;
        arr[n + 1] = 1;
        for (int i = 0; i < n; i++) {
            arr[i + 1] = nums[i];
        }
        for (int i = 1; i <= n; i++) {
            dp[i][0] = arr[i - 1] * arr[i] * arr[i + 1];
        }
        for (int l = 1; l < n; l++) {
            for (int i = 1; i + l <= n; i++) {
                dp[i][l] = max(
                    arr[i - 1] * arr[i] * arr[i + l + 1] + dp[i + 1][l - 1],
                    dp[i][l - 1] + arr[i - 1] * arr[i + l] * arr[i + l + 1]);
                for (int j = i + 1; j < i + l; j++) {
                    dp[i][l] =
                        max(dp[i][l], dp[i][j - i - 1] +
                                          arr[i - 1] * arr[j] * arr[l + i + 1] +
                                          dp[j + 1][l - 1 - j + i]);
                }
            }
        }
        return dp[1][n - 1];
    }
};
