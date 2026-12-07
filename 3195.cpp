#include <iostream>
using namespace std;


static const char _ = []() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    return 0;
}();

class Solution {
   public:
    int minimumArea(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int north = -1;
        int south = m;
        int east = -1;
        int west = n;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == 1) {
                    north = max(north, i);
                    south = min(south, i);
                    east = max(east, j);
                    west = min(west, j);
                }
            }
        }
        return (north - south + 1) * (east - west + 1);
    }
};
