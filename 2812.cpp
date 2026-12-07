using namespace std;


struct Data {
    int i;
    int j;
    int d;
};
const int N = 400;
Data q[N * N];
int dir[5]{0, 1, 0, -1, 0};
Data q2[N * N * 2];

class Solution {
   public:
    int maximumSafenessFactor(vector<vector<int>>& grid) {
        int n = grid.size();
        int l = 0;
        int r = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j]) {
                    q[r++] = {i, j, 1};
                }
            }
        }
        while (l < r) {
            Data u = q[l++];
            for (int k = 0; k < 4; k++) {
                int x = u.i + dir[k];
                int y = u.j + dir[k + 1];
                if (x < 0 || y < 0 || x >= n || y >= n) {
                    continue;
                }
                if (grid[x][y]) {
                    continue;
                }
                grid[x][y] = u.d + 1;
                q[r++] = {x, y, u.d + 1};
            }
        }
        l = n * n;
        r = l;
        q2[r++] = {0, 0, grid[0][0]};
        int res = grid[0][0];
        grid[0][0] = 0;
        while (l < r) {
            Data u = q2[l++];
            res = min(res, u.d);
            if (u.i == n - 1 && u.j == n - 1) {
                break;
            }
            for (int k = 0; k < 4; k++) {
                int x = u.i + dir[k];
                int y = u.j + dir[k + 1];
                if (x < 0 || y < 0 || x >= n || y >= n) {
                    continue;
                }
                if (!grid[x][y]) {
                    continue;
                }
                if (grid[x][y] < res) {
                    q2[r++] = {x, y, grid[x][y]};
                } else {
                    q2[--l] = {x, y, grid[x][y]};
                }
                grid[x][y] = 0;
            }
        }
        return res - 1;
    }
};
