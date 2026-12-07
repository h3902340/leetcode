using namespace std;


struct Data {
    int i;
    int j;
};
int dp[1 << 8];
class Solution {
   public:
    int minimumMoves(vector<vector<int>>& grid) {
        vector<Data> a;
        vector<Data> b;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                for (int k = 1; k < grid[i][j]; k++) {
                    a.push_back({i, j});
                }
                if (grid[i][j] == 0) {
                    b.push_back({i, j});
                }
            }
        }
        int k = a.size();
        int l = 1 << k;
        dp[0] = 0;
        for (int i = 1; i < l; i++) {
            dp[i] = INT32_MAX;
            int c = __builtin_popcount(i);
            for (int j = 0; j < k; j++) {
                if (i & (1 << j)) {
                    dp[i] =
                        min(dp[i], dp[i ^ (1 << j)] + abs(a[j].i - b[c - 1].i) +
                                       abs(a[j].j - b[c - 1].j));
                }
            }
        }
        return dp[l - 1];
    }
};
