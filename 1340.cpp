using namespace std;


const int N = 1000;
int dp[N];
class Solution {
   public:
    int maxJumps(vector<int>& arr, int d) {
        int n = arr.size();
        for (int i = 0; i < n; i++) {
            dp[i] = -1;
        }
        int res = 0;
        for (int i = 0; i < n; i++) {
            res = max(res, dfs(i, d, arr, n));
        }
        return res;
    }
    int dfs(int i, int d, vector<int>& arr, int n) {
        if (dp[i] != -1) {
            return dp[i];
        }
        dp[i] = 1;
        for (int j = i + 1; j <= min(n - 1, i + d); j++) {
            if (arr[i] <= arr[j]) {
                break;
            }
            dp[i] = max(dp[i], 1 + dfs(j, d, arr, n));
        }
        for (int j = i - 1; j >= max(0, i - d); j--) {
            if (arr[i] <= arr[j]) {
                break;
            }
            dp[i] = max(dp[i], 1 + dfs(j, d, arr, n));
        }
        return dp[i];
    }
};
