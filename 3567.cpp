#include <set>
#include <vector>


using namespace std;


const int KMAX = 30;
int arr[KMAX * KMAX];

class Solution {
   public:
    vector<vector<int>> minAbsDiff(vector<vector<int>>& grid, int k) {
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> res(m - k + 1, vector<int>(n - k + 1, 0));
        if (k == 1) {
            return res;
        }
        for (int x = 0; x < m - k + 1; x++) {
            for (int y = 0; y < n - k + 1; y++) {
                int t = 0;
                for (int i = 0; i < k; i++) {
                    for (int j = 0; j < k; j++) {
                        arr[t++] = grid[x + i][y + j];
                    }
                }
                sort(begin(arr), begin(arr) + t);
                int pre = arr[0];
                int min = INT32_MAX;
                for (int i = 1; i < t; i++) {
                    if (arr[i] == pre) {
                        continue;
                    }
                    int diff = arr[i] - pre;
                    if (min > diff) {
                        min = diff;
                    }
                    pre = arr[i];
                }
                if (pre == arr[0]) {
                    res[x][y] = 0;
                } else {
                    res[x][y] = min;
                }
            }
        }
        return res;
    }
};
