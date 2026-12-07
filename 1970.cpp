#include <vector>


using namespace std;


const int N = 2e4;
const int DIR_LEN = 8;
const int DIR[DIR_LEN][2] = {{0, 1},   {1, 0},  {0, -1}, {-1, 0},
                             {-1, -1}, {-1, 1}, {1, -1}, {1, 1}};
int parent[N + 2];
int find(int u) {
    int p = u;
    while (parent[p] >= 0) {
        p = parent[p];
    }
    while (parent[u] >= 0) {
        int tmp = parent[u];
        parent[u] = p;
        u = tmp;
    }
    return p;
}
void unite(int u, int v) {
    int a = find(u);
    int b = find(v);
    if (b != a) {
        parent[b] = a;
    }
}
void init(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
    }
}

class Solution {
   public:
    int latestDayToCross(int row, int col, vector<vector<int>>& cells) {
        int n = cells.size();
        init(n + 2);
        int s = 0;
        int t = n + 1;
        int i = 0;
        for (; i < n; i++) {
            int x = cells[i][0];
            int y = cells[i][1];
            int v = (x - 1) * col + y;
            parent[v] = -2;
            for (int j = 0; j < DIR_LEN; j++) {
                int x2 = x + DIR[j][0];
                int y2 = y + DIR[j][1];
                if (x2 == 0 || x2 > row || y2 == 0 || y2 > col) {
                    continue;
                }
                int v2 = (x2 - 1) * col + y2;
                if (parent[v2] != -1) {
                    unite(v, v2);
                }
            }
            if (y == 1) {
                unite(s, v);
            } else if (y == col) {
                unite(t, v);
            }
            if (i < col - 1) {
                continue;
            }
            if (find(s) == find(t)) {
                break;
            }
        }
        return i;
    }
};
