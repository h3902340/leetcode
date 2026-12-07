using namespace std;


struct Data {
    int v;
    int i;
    int j;
};
const int DIR[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
const auto cmp = [](Data& a, Data& b) { return a.v > b.v; };

class Solution {
   public:
    int trapRainWater(vector<vector<int>>& heightMap) {
        int m = heightMap.size();
        int n = heightMap[0].size();
        priority_queue<Data, vector<Data>, decltype(cmp)> pq(cmp);
        for (int i = 0; i < m; i++) {
            pq.push({heightMap[i][0], i, 0});
            pq.push({heightMap[i][n - 1], i, n - 1});
            heightMap[i][0] = -1;
            heightMap[i][n - 1] = -1;
        }
        for (int j = 1; j < n - 1; j++) {
            pq.push({heightMap[0][j], 0, j});
            pq.push({heightMap[m - 1][j], m - 1, j});
            heightMap[0][j] = -1;
            heightMap[m - 1][j] = -1;
        }
        int res = 0;
        while (!pq.empty()) {
            Data t = pq.top();
            pq.pop();
            for (auto& dir : DIR) {
                int x = t.i + dir[0];
                int y = t.j + dir[1];
                if (x < 0 || y < 0 || x >= m || y >= n) {
                    continue;
                }
                if (heightMap[x][y] == -1) {
                    continue;
                }
                if (heightMap[x][y] < t.v) {
                    res += t.v - heightMap[x][y];
                    pq.push({t.v, x, y});
                } else {
                    pq.push({heightMap[x][y], x, y});
                }
                heightMap[x][y] = -1;
            }
        }
        return res;
    }
};
