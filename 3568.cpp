#include <vector>


using namespace std;


struct Data {
    int i;
    int j;
    int energy;
    int litter;
    int move;
};
const int M = 20;
const int N = 20;
const int E = 50;
const int L = 10;
const int dir[4][2]{{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
Data q[M * N * E * (1 << L)];
int vis[M][N][1 << L];
int litterMap[M][N];

class Solution {
   public:
    int minMoves(vector<string>& classroom, int energy) {
        int m = classroom.size();
        int n = classroom[0].size();
        int l = 0;
        int r = 0;
        int totalLitter = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int c = classroom[i][j];
                if (c == 'S') {
                    Data node = {i, j, energy, 0, 0};
                    q[r++] = node;
                } else {
                    if (c == 'L') {
                        litterMap[i][j] = totalLitter;
                        totalLitter++;
                    }
                }
            }
        }
        totalLitter = (1 << totalLitter) - 1;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                for (int l = 0; l <= totalLitter; l++) {
                    vis[i][j][l] = -1;
                }
            }
        }
        vis[q[0].i][q[0].j][0] = energy;
        int min = INT32_MAX;
        bool success = false;
        while (l < r) {
            Data f = q[l++];
            if (f.litter == totalLitter) {
                if (min > f.move) {
                    min = f.move;
                }
                success = true;
            }
            if (f.energy == 0) {
                continue;
            }
            for (int i = 0; i < 4; i++) {
                int a = f.i + dir[i][0];
                int b = f.j + dir[i][1];
                if (a < 0 || a >= m || b < 0 || b >= n) {
                    continue;
                }
                int c = classroom[a][b];
                if (c == 'X') continue;
                if (c == 'L') {
                    int bit = 1 << litterMap[a][b];
                    if (vis[a][b][f.litter | bit] >= f.energy - 1) {
                        continue;
                    }
                    Data node = {a, b, f.energy - 1, f.litter | bit,
                                 f.move + 1};
                    q[r++] = node;
                    vis[a][b][node.litter] = node.energy;
                } else if (c == 'R') {
                    if (vis[a][b][f.litter] == energy) {
                        continue;
                    }
                    Data node = {a, b, energy, f.litter, f.move + 1};
                    q[r++] = node;
                    vis[a][b][node.litter] = energy;
                } else {
                    if (vis[a][b][f.litter] >= f.energy - 1) {
                        continue;
                    }
                    Data node = {a, b, f.energy - 1, f.litter, f.move + 1};
                    q[r++] = node;
                    vis[a][b][node.litter] = node.energy;
                }
            }
        }
        if (success) {
            return min;
        }
        return -1;
    }
};
