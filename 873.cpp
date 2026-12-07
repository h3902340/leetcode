using namespace std;


const int N = 1e3;
int dp[N][N];

class Solution {
   public:
    int lenLongestFibSubseq(vector<int>& arr) {
        int n = arr.size();
        for (int i = 0; i < n - 1; i++) {
            for (int j = i + 1; j < n; j++) {
                dp[i][j] = 0;
            }
        }
        int res = 0;
        for (int i = 2; i < n; i++) {
            int l = 0;
            int r = i - 1;
            while (l < r) {
                int s = arr[l] + arr[r];
                if (s < arr[i]) {
                    l++;
                } else if (s > arr[i]) {
                    r--;
                } else {
                    dp[r][i] = dp[l][r] + 1;
                    res = max(res, dp[r][i]);
                    l++;
                    r--;
                }
            }
        }
        if (res == 0) {
            return 0;
        }
        return res + 2;
    }
};
