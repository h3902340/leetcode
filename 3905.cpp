using namespace std;


struct Data {
    int i;
    int j;
    int k;
    int t;
};
const int dir[5]{0, 1, 0, -1, 0};
class Solution {
   public:
    vector<vector<int>> colorGrid(int n, int m, vector<vector<int>>& sources) {
        vector<vector<int>> res(n, vector<int>(m));
        vector<vector<int>> vis(n, vector<int>(m));
        queue<Data> q;
        for (auto& e : sources) {
            q.push({e[0], e[1], e[2], 2});
            res[e[0]][e[1]] = e[2];
            vis[e[0]][e[1]] = 1;
        }
        while (!q.empty()) {
            Data u = q.front();
            q.pop();
            for (int i = 0; i < 4; i++) {
                int x = u.i + dir[i];
                int y = u.j + dir[i + 1];
                if (x < 0 || y < 0 || x >= n || y >= m) {
                    continue;
                }
                if (vis[x][y] == 0) {
                    res[x][y] = u.k;
                } else if (vis[x][y] == u.t && res[x][y] < u.k) {
                    res[x][y] = u.k;
                } else {
                    continue;
                }
                vis[x][y] = u.t;
                q.push({x, y, u.k, u.t + 1});
            }
        }
        return res;
    }
};
