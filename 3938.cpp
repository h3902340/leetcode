class Solution {
public:
    int maxScore(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int res = INT32_MIN;
        for (int i = 0; i < m; i++) {
            int a = 0;
            int l = 0;
            for (int j = 0; j < n; j++) {
                if (a <= 0) {
                    if(l>0)
                    res=max(res,a+grid[i][j]);
                    a = grid[i][j];
                    l = 1;
                } else {
                    a += grid[i][j];
                    l++;
                }
                if (i == 0 || i == m - 1 || j == 0 || j == n - 1) {
                    if (l > 1) {
                        res = max(res, a);
                    }
                } else {
                    res = max(res, a);
                }
            }
        }
        for (int j = 0; j < n; j++) {
            int a = 0;
            int l = 0;
            for (int i = 0; i < m; i++) {
                if (a <= 0) {
                    if(l>0)
                    res=max(res,a+grid[i][j]);
                    a = grid[i][j];
                    l = 1;
                } else {
                    a += grid[i][j];
                    l++;
                }
                if (i == 0 || i == m - 1 || j == 0 || j == n - 1) {
                    if (l > 1) {
                        res = max(res, a);
                    }
                } else {
                    res = max(res, a);
                }
            }
        }
        return res;
    }
};