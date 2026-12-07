using namespace std;


class Solution {
   public:
    int maxSideLength(vector<vector<int>>& mat, int threshold) {
        int m = mat.size();
        int n = mat[0].size();
        int l = 1;
        int lmax = min(m, n);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (j > 0) {
                    mat[i][j] += mat[i][j - 1];
                }
                if (i > 0) {
                    mat[i][j] += mat[i - 1][j];
                }
                if (i > 0 && j > 0) {
                    mat[i][j] -= mat[i - 1][j - 1];
                }
                if (i < l - 1 || j < l - 1) {
                    continue;
                }
                int cap = min(i + 1, j + 1);
                if (l > cap) {
                    continue;
                }
                for (; l <= cap; l++) {
                    int s = mat[i][j];
                    if (i >= l) {
                        s -= mat[i - l][j];
                    }
                    if (j >= l) {
                        s -= mat[i][j - l];
                    }
                    if (i >= l && j >= l) {
                        s += mat[i - l][j - l];
                    }
                    if (s > threshold) {
                        break;
                    }
                }
                if (l > lmax) {
                    break;
                }
            }
            if (l > lmax) {
                break;
            }
        }
        return l - 1;
    }
};
