using namespace std;


class Solution {
   public:
    int minimumOR(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int res = 0;
        for (int b = 1 << 16; b > 0; b >>= 1) {
            int mask = res ^ (b - 1);
            for (int i = 0; i < m; i++) {
                bool allSet = true;
                for (int j = 0; j < n; j++) {
                    if ((grid[i][j] & mask) == grid[i][j]) {
                        allSet = false;
                        break;
                    }
                }
                if (allSet) {
                    res |= b;
                    break;
                }
            }
        }
        return res;
    }
};
