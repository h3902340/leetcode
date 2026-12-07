using namespace std;


const int M = 50;
const int N = 50;
int a1[M][N];
int a4[M][N];

class Solution {
   public:
    vector<int> getBiggestThree(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        for (int i = 0; i < m; i++) {
            a1[i][0] = grid[i][0];
            a4[i][0] = grid[i][0];
        }
        for (int j = 1; j < n; j++) {
            for (int i = 0; i < m; i++) {
                a1[i][j] = grid[i][j];
                a4[i][j] = grid[i][j];
                if (i + 1 < m) {
                    a1[i][j] += a1[i + 1][j - 1];
                }
                if (i - 1 >= 0) {
                    a4[i][j] += a4[i - 1][j - 1];
                }
            }
        }
        priority_queue<int> pq;
        int cap = (min(m, n) + 1) >> 1;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                pq.push(grid[i][j]);
            }
        }
        for (int l = 1; l < cap; l++) {
            for (int i = l; i + l < m; i++) {
                for (int j = l; j + l < n; j++) {
                    int p1 = a1[i - l][j] - a1[i][j - l];
                    int p2 = a4[i][j + l] - a4[i - l][j];
                    int p3 = a1[i + 1][j + l - 1];
                    int p4 = a4[i + l - 1][j - 1];
                    if (i + l + 1 < m) {
                        p3 -= a1[i + l + 1][j - 1];
                    }
                    if (j - l - 1 >= 0) {
                        p4 -= a4[i - 1][j - l - 1];
                    }
                    pq.push(p1 + p2 + p3 + p4);
                }
            }
        }
        vector<int> res;
        res.push_back(pq.top());
        pq.pop();
        while (!pq.empty() && res.size() < 3) {
            if (res.back() != pq.top()) {
                res.push_back(pq.top());
            }
            pq.pop();
        }
        return res;
    }
};
