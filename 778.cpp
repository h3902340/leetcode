using namespace std;


struct Pos {
    int i;
    int j;
};
const int NIL = -1;
const int N = 50;
const int DIR[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
int parent[N * N];
Pos mp[N * N];
class Solution {
   public:
    int swimInWater(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                mp[grid[i][j]] = {i, j};
                parent[grid[i][j]] = NIL;
            }
        }
        int start = grid[0][0];
        int end = grid[m - 1][n - 1];
        int len = m * n;
        for (int i = 0; i < len; i++) {
            Pos& pos = mp[i];
            for (auto& d : DIR) {
                int x = pos.i + d[0];
                int y = pos.j + d[1];
                if (x < 0 || x >= m || y < 0 || y >= n) {
                    continue;
                }
                if (grid[x][y] < i) {
                    int p1 = find(grid[x][y]);
                    int p2 = find(i);
                    if (p1 != p2) {
                        parent[p1] = p2;
                    }
                }
            }
            if (find(start) == find(end)) {
                return i;
            }
        }
        return -1;
    }
    int find(int u) {
        int p = u;
        while (parent[p] != NIL) {
            p = parent[p];
        }
        // collapsing
        while (parent[u] != NIL) {
            int tmp = parent[u];
            parent[u] = p;
            u = tmp;
        }
        return p;
    }
};
