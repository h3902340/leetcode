using namespace std;


const int N = 300;
const int C = 26;
const int MAX = C * N;
int dp[2][C];
int dis(int a, int b) { return abs(a % 6 - b % 6) + abs(a / 6 - b / 6); }
class Solution {
   public:
    int minimumDistance(string word) {
        int n = word.size();
        for (int i = 0; i < C; i++) {
            dp[0][i] = 0;
        }
        int p = 0;
        int q = 1;
        for (int k = 1; k < n; k++) {
            int t = word[k] - 'A';
            int u = word[k - 1] - 'A';
            for (int i = 0; i < C; i++) {
                dp[q][i] = MAX;
            }
            for (int i = 0; i < C; i++) {
                dp[q][i] = min(dp[q][i], dp[p][i] + dis(u, t));
                dp[q][u] = min(dp[q][u], dp[p][i] + dis(i, t));
            }
            swap(p, q);
        }
        int res = MAX;
        for (int i = 0; i < C; i++) {
            res = min(res, dp[p][i]);
        }
        return res;
    }
};
