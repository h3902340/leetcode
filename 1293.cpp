using namespace std;


struct Data {
    int i;
    int j;
    int k;
    int l;
};
const int M = 40;
const int N = 40;
const int K = M * N;
const int DIR[5]{0, 1, 0, -1, 0};
Data q[M * N * (K + 1)];
bool vis[M][N][K + 1];
class Solution {
   public:
    int shortestPath(vector<vector<int>>& grid, int k) {
        int m = grid.size();
        int n = grid[0].size();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                for (int k = m * n - 1; k >= 0; k--) {
                    vis[i][j][k] = false;
                }
            }
        }
        int l = 0;
        int r = 1;
        q[0] = {0, 0, 0, 0};
        while (l < r) {
            Data u = q[l++];
            if (u.i == m - 1 && u.j == n - 1) {
                return u.l;
            }
            for (int i = 0; i < 4; i++) {
                int x = u.i + DIR[i];
                int y = u.j + DIR[i + 1];
                if (x < 0 || y < 0 || x >= m || y >= n) {
                    continue;
                }
                int z = u.k;
                if (grid[x][y] == 1) {
                    z++;
                }
                if (z > k) {
                    continue;
                }
                if (vis[x][y][z]) {
                    continue;
                }
                vis[x][y][z] = true;
                q[r++] = {x, y, z, u.l + 1};
            }
        }
        return -1;
    }
};
