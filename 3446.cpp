using namespace std;


const int N = 10;
int temp[N];

class Solution {
   public:
    vector<vector<int>> sortMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        for (int j = n - 1; j > 0; j--) {
            int idx = 0;
            int i = 0;
            int jold = j;
            while (i >= 0 && i < n && j >= 0 && j < n) {
                temp[idx++] = grid[i][j];
                i++;
                j++;
            }
            sort(begin(temp), begin(temp) + idx);
            i = 0;
            j = jold;
            for (int k = 0; k < idx; k++) {
                grid[i][j] = temp[k];
                i++;
                j++;
            }
            j = jold;
        }
        for (int i = 0; i < n; i++) {
            int idx = 0;
            int iold = i;
            int j = 0;
            while (i >= 0 && i < n && j >= 0 && j < n) {
                temp[idx++] = grid[i][j];
                i++;
                j++;
            }
            sort(begin(temp), begin(temp) + idx, greater<int>());
            i = iold;
            j = 0;
            for (int k = 0; k < idx; k++) {
                grid[i][j] = temp[k];
                i++;
                j++;
            }
            i = iold;
        }
        return grid;
    }
};
