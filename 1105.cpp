using namespace std;


const int N = 1000;
int dp[N + 1];
class Solution {
   public:
    int minHeightShelves(vector<vector<int>>& books, int shelfWidth) {
        int n = books.size();
        dp[0] = 0;
        for (int i = 1; i <= n; i++) {
            int w = 0;
            int h = 0;
            dp[i] = INT32_MAX;
            for (int j = i; j >= 1; j--) {
                w += books[j - 1][0];
                h = max(h, books[j - 1][1]);
                if (w > shelfWidth) {
                    break;
                }
                dp[i] = min(dp[i], h + dp[j - 1]);
            }
        }
        return dp[n];
    }
};
