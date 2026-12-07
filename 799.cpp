using namespace std;


const int C = 100;
double dp[C];

class Solution {
   public:
    double champagneTower(int poured, int query_row, int query_glass) {
        dp[0] = poured;
        for (int i = 0; i < query_row; i++) {
            dp[i + 1] = 0;
            for (int j = i; j >= 0; j--) {
                if (dp[j] < 1) {
                    dp[j] = 0;
                    continue;
                }
                double half = .5f * (dp[j] - 1);
                dp[j + 1] += half;
                dp[j] = half;
            }
        }
        double res = dp[query_glass];
        if (res > 1) {
            res = 1;
        }
        return res;
    }
};
