using namespace std;


const int COLS = 200;
int h[COLS + 1];
int st[COLS + 1];

class Solution {
   public:
    int maximalRectangle(vector<vector<char>>& matrix) {
        int rows = matrix.size();
        int cols = matrix[0].size();
        for (int j = 0; j <= cols; j++) {
            h[j] = 0;
        }
        st[0] = -1;
        int res = 0;
        for (int i = 0; i < rows; i++) {
            int t = 0;
            for (int j = 0; j <= cols; j++) {
                if (j < cols) {
                    if (matrix[i][j] == '1') {
                        h[j]++;
                    } else {
                        h[j] = 0;
                    }
                }
                int d = h[j];
                while (t > 0) {
                    int a = h[st[t]];
                    if (a <= d) {
                        break;
                    }
                    t--;
                    int b = j - st[t] - 1;
                    int c = a * b;
                    res = max(res, c);
                }
                st[++t] = j;
            }
        }
        return res;
    }
};
