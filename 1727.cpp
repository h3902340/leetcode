using namespace std;


struct Data {
    int h;
    int i;
};
const int N = 1e5;
Data h[2][N];
bool seen[N];
class Solution {
   public:
    int largestSubmatrix(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();
        int res = 0;
        int p = 0;
        int q = 1;
        int x = 0;
        int y = 0;
        for (int i = 0; i < m; i++) {
            y = 0;
            for (int j = 0; j < x; j++) {
                if (matrix[i][h[p][j].i]) {
                    h[q][y++] = {h[p][j].h + 1, h[p][j].i};
                    seen[h[p][j].i] = true;
                }
            }
            for (int j = 0; j < n; j++) {
                if (!seen[j] && matrix[i][j]) {
                    h[q][y++] = {1, j};
                }
                seen[j] = false;
            }
            int l = 0;
            for (int j = 0; j < y; j++) {
                l = h[q][j].h;
                res = max(res, l * (j + 1));
            }
            swap(p, q);
            swap(x, y);
        }
        return res;
    }
};
