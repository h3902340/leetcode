using namespace std;


class Solution {
   public:
    vector<vector<int>> rangeAddQueries(int n, vector<vector<int>>& queries) {
        int q = queries.size();
        vector<vector<int>> res(n, vector<int>(n));
        for (int i = 0; i < q; i++) {
            int r1 = queries[i][0];
            int c1 = queries[i][1];
            int r2 = queries[i][2];
            int c2 = queries[i][3];
            res[r1][c1]++;
            if (c2 + 1 < n) {
                res[r1][c2 + 1]--;
            }
            if (r2 + 1 < n) {
                res[r2 + 1][c1]--;
                if (c2 + 1 < n) {
                    res[r2 + 1][c2 + 1]++;
                }
            }
        }
        for (int i = 1; i < n; i++) {
            res[i][0] += res[i - 1][0];
            res[0][i] += res[0][i - 1];
        }
        for (int i = 1; i < n; i++) {
            for (int j = 1; j < n; j++) {
                res[i][j] += res[i - 1][j] + res[i][j - 1] - res[i - 1][j - 1];
            }
        }
        return res;
    }
};
