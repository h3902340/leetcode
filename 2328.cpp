using namespace std;


const int dir[5]{0, 1, 0, -1, 0};
const int M = 1000;
const int N = 1000;
const int MOD = 1e9 + 7;
int memo[M][N];
int add(int a, int b) { return (a + b) % MOD; }
class Solution {
   public:
    int countPaths(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                memo[i][j] = 0;
            }
        }
        int res = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                res = add(res, dfs(i, j, grid, m, n));
            }
        }
        return res;
    }
    int dfs(int i, int j, vector<vector<int>>& grid, int m, int n) {
        if (memo[i][j] != 0) {
            return memo[i][j];
        }
        int res = 1;
        for (int k = 0; k < 4; k++) {
            int x = i + dir[k];
            int y = j + dir[k + 1];
            if (x < 0 || y < 0 || x >= m || y >= n) {
                continue;
            }
            if (grid[x][y] <= grid[i][j]) {
                continue;
            }
            res = add(res, dfs(x, y, grid, m, n));
        }
        memo[i][j] = res;
        return res;
    }
};
