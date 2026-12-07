using namespace std;


class Solution {
   public:
    int countUnguarded(int m, int n, vector<vector<int>>& guards,
                       vector<vector<int>>& walls) {
        vector<vector<int>> grid(m, vector<int>(n, 0));
        for (auto& w : walls) {
            grid[w[0]][w[1]] = 1;
        }
        for (auto& g : guards) {
            grid[g[0]][g[1]] = 2;
        }
        int res = m * n - walls.size() - guards.size();
        for (int i = 0; i < m; i++) {
            int start = 0;
            bool isGuarded = false;
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 0) {
                    if (isGuarded) {
                        grid[i][j] = 3;
                        res--;
                        start = j + 1;
                    }
                    continue;
                }
                if (grid[i][j] == 1) {
                    start = j + 1;
                    isGuarded = false;
                    continue;
                }
                if (grid[i][j] == 2) {
                    for (int k = start; k < j; k++) {
                        grid[i][k] = 3;
                    }
                    res -= (j - start);
                    start = j + 1;
                    isGuarded = true;
                }
            }
        }
        for (int j = 0; j < n; j++) {
            int start = 0;
            bool isGuarded = false;
            for (int i = 0; i < m; i++) {
                if (grid[i][j] == 0) {
                    if (isGuarded) {
                        if (grid[i][j] != 3) {
                            grid[i][j] = 3;
                            res--;
                        }
                    }
                    continue;
                }
                if (grid[i][j] == 1) {
                    start = i + 1;
                    isGuarded = false;
                    continue;
                }
                if (grid[i][j] == 2) {
                    for (int k = start; k < i; k++) {
                        if (grid[k][j] != 3) {
                            grid[k][j] = 3;
                            res--;
                        }
                    }
                    start = i + 1;
                    isGuarded = true;
                }
            }
        }
        return res;
    }
};
