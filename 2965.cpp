#include <vector>


using namespace std;


class Solution {
   public:
    vector<int> findMissingAndRepeatedValues(vector<vector<int>>& grid) {
        int n = grid.size();
        int a = 0;
        int b = 0;
        int cnt = 1;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int e = grid[i][j];
                a += e - cnt;
                b += e * e - cnt * cnt;
                cnt++;
            }
        }
        int c = b / a;
        return {(c + a) >> 1, (c - a) >> 1};
    }
};
