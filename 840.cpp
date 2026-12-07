using namespace std;


class Solution {
   public:
    int numMagicSquaresInside(vector<vector<int>>& grid) {
        int row = grid.size();
        int col = grid[0].size();
        int res = 0;
        for (int i = 1; i < row - 1; i++) {
            for (int j = 1; j < col - 1; j++) {
                if (grid[i][j] == 5) {
                    if ((grid[i - 1][j - 1] & 1) == 0 &&
                        (grid[i - 1][j + 1] & 1) == 0 &&
                        (grid[i + 1][j - 1] & 1) == 0 &&
                        (grid[i + 1][j + 1] & 1) == 0 &&
                        grid[i - 1][j - 1] + grid[i + 1][j + 1] == 10 &&
                        grid[i - 1][j + 1] + grid[i + 1][j - 1] == 10 &&
                        grid[i - 1][j - 1] + grid[i][j - 1] +
                                grid[i + 1][j - 1] ==
                            15 &&
                        grid[i - 1][j + 1] + grid[i][j + 1] +
                                grid[i + 1][j + 1] ==
                            15 &&
                        grid[i - 1][j - 1] + grid[i - 1][j] +
                                grid[i - 1][j + 1] ==
                            15 &&
                        grid[i + 1][j - 1] + grid[i + 1][j] +
                                grid[i + 1][j + 1] ==
                            15) {
                        res++;
                    }
                    j++;
                }
            }
        }
        return res;
    }
};
