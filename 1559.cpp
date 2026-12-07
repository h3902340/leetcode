using namespace std;


const int M = 500;
const int N = 500;
const int dir[5]{0, 1, 0, -1, 0};
bool vis[M][N];
class Solution {
   public:
    bool containsCycle(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                vis[i][j] = false;
            }
        }
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (vis[i][j]) {
                    continue;
                }
                bool a = dfs(i, j, -1, -1, grid, m, n);
                if (a) {
                    return true;
                }
            }
        }
        return false;
    }
    bool dfs(int i, int j, int prei, int prej, vector<vector<char>>& grid,
             int m, int n) {
        vis[i][j] = true;
        for (int k = 0; k < 4; k++) {
            int x = i + dir[k];
            int y = j + dir[k + 1];
            if (x < 0 || y < 0 || x >= m || y >= n) {
                continue;
            }
            if (grid[x][y] != grid[i][j]) {
                continue;
            }
            if (vis[x][y]) {
                if (x != prei || y != prej) {
                    return true;
                }
                continue;
            }
            bool a = dfs(x, y, i, j, grid, m, n);
            if (a) {
                return true;
            }
        }
        return false;
    }
};
