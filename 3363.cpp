using namespace std;


class Solution {
   public:
    int maxCollectedFruits(vector<vector<int>>& fruits) {
        int n = fruits.size();
        int half = n >> 1;
        int res = 0;
        for (int i = 0; i < n; i++) {
            res += fruits[i][i];
        }
        int idx = 0;
        int nxt = 1;
        for (int i = 1; i < half; i++) {
            for (int j = 0; j <= i; j++) {
                int a = 0;
                int b = 0;
                for (int k = j - 1; k <= j + 1; k++) {
                    if (k < 0) {
                        continue;
                    }
                    if (k >= i) {
                        break;
                    }
                    a = max(a, fruits[idx][n - 1 - k]);
                    b = max(b, fruits[n - 1 - k][idx]);
                }
                fruits[nxt][n - 1 - j] += a;
                fruits[n - 1 - j][nxt] += b;
            }
            idx = nxt;
            nxt++;
        }
        if (n & 1) {
            for (int j = 0; j <= half - 1; j++) {
                int a = 0;
                int b = 0;
                for (int k = j - 1; k <= j + 1; k++) {
                    if (k < 0) {
                        continue;
                    }
                    if (k >= half) {
                        break;
                    }
                    a = max(a, fruits[idx][n - 1 - k]);
                    b = max(b, fruits[n - 1 - k][idx]);
                }
                fruits[nxt][n - 1 - j] += a;
                fruits[n - 1 - j][nxt] += b;
            }
            idx = nxt;
            nxt++;
        }
        for (int i = half - 2; i >= 0; i--) {
            for (int j = 0; j <= i; j++) {
                int a = 0;
                int b = 0;
                for (int k = j - 1; k <= j + 1; k++) {
                    if (k < 0) {
                        continue;
                    }
                    if (k > i + 1) {
                        break;
                    }
                    a = max(a, fruits[idx][n - 1 - k]);
                    b = max(b, fruits[n - 1 - k][idx]);
                }
                fruits[nxt][n - 1 - j] += a;
                fruits[n - 1 - j][nxt] += b;
            }
            idx = nxt;
            nxt++;
        }
        res += fruits[n - 2][n - 1];
        res += fruits[n - 1][n - 2];
        return res;
    }
};
