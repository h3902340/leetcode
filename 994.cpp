#include <vector>


using namespace std;


struct Coor {
    int i;
    int j;
    int t;
};
const int M = 10;
const int N = 10;
Coor q[M * N];
const int DIR = 4;
const int dir[DIR][2] = {{0, -1}, {0, 1}, {1, 0}, {-1, 0}};
class Solution {
   public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int cnt = 0;
        int l = 0;
        int r = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 2) {
                    q[r] = {i, j, 0};
                    r++;
                } else if (grid[i][j] == 1) {
                    cnt++;
                }
            }
        }
        int res = 0;
        while (l < r) {
            Coor f = q[l++];
            for (int i = 0; i < DIR; i++) {
                int x = f.i + dir[i][0];
                int y = f.j + dir[i][1];
                if (x < 0 || x >= m || y < 0 || y >= n) continue;
                if (grid[x][y] == 1) {
                    q[r++] = {x, y, f.t + 1};
                    grid[x][y] = 2;
                    res = f.t + 1;
                    cnt--;
                }
            }
        }
        if (cnt > 0) {
            return -1;
        }
        return res;
    }
};
