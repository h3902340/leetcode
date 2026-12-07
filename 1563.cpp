#include <vector>


using namespace std;


const int N = 500;
int dp[N][N];
int ll[N][N];
int rr[N][N];

class Solution {
   public:
    int stoneGameV(vector<int>& stoneValue) {
        int n = stoneValue.size();
        dp[0][0] = 0;
        ll[0][0] = stoneValue[0];
        rr[0][0] = stoneValue[0];
        for (int i = 1; i < n; i++) {
            dp[i][i] = 0;
            ll[i][i] = stoneValue[i];
            rr[i][i] = stoneValue[i];
            stoneValue[i] += stoneValue[i - 1];
        }
        for (int j = 1; j < n; j++) {
            for (int i = 0; i + j < n; i++) {
                int tmp = -1;
                int l = 0;
                int r = j - 1;
                int max = -1;
                while (l <= r) {
                    int mid = (l + r) >> 1;
                    int a = stoneValue[i + mid];
                    if (i > 0) {
                        a -= stoneValue[i - 1];
                    }
                    int b = stoneValue[i + j] - stoneValue[i + mid];
                    if (a > b) {
                        r = mid - 1;
                    } else {
                        l = mid + 1;
                        max = mid;
                    }
                }
                if (max != -1) {
                    int a = stoneValue[i + max];
                    if (i > 0) {
                        a -= stoneValue[i - 1];
                    }
                    int b = stoneValue[i + j] - stoneValue[i + max];
                    int c = ll[i][i + max];
                    if (tmp < c) {
                        tmp = c;
                    }
                    if (a == b) {
                        int c2 = rr[i + max + 1][i + j];
                        if (tmp < c2) {
                            tmp = c2;
                        }
                    }
                }
                // break even
                max++;
                if (max < j) {
                    int a = stoneValue[i + max];
                    if (i > 0) {
                        a -= stoneValue[i - 1];
                    }
                    int b = stoneValue[i + j] - stoneValue[i + max];
                    int c = rr[i + max + 1][i + j];
                    if (tmp < c) {
                        tmp = c;
                    }
                    if (a == b) {
                        int c2 = ll[i][i + max];
                        if (tmp < c2) {
                            tmp = c2;
                        }
                    }
                }
                dp[i][i + j] = tmp;
                tmp += stoneValue[i + j];
                if (i > 0) {
                    tmp -= stoneValue[i - 1];
                }
                if (ll[i][i + j - 1] < tmp) {
                    ll[i][i + j] = tmp;
                } else {
                    ll[i][i + j] = ll[i][i + j - 1];
                }
                if (rr[i + 1][i + j] < tmp) {
                    rr[i][i + j] = tmp;
                } else {
                    rr[i][i + j] = rr[i + 1][i + j];
                }
            }
        }
        return dp[0][n - 1];
    }
};
