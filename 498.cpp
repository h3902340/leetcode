using namespace std;


const int DIR = 3;
const int UP_DIR[DIR][2]{{-1, 1}, {0, 1}, {1, 0}};
const int DOWN_DIR[DIR][2]{{1, -1}, {1, 0}, {0, 1}};
class Solution {
   public:
    vector<int> findDiagonalOrder(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        int dim = m * n;
        vector<int> res(dim);
        int i = 0;
        int j = 0;
        bool isDown = false;
        for (int idx = 0; idx < dim; idx++) {
            res[idx] = mat[i][j];
            if (isDown) {
                for (int k = 0; k < DIR; k++) {
                    int x = i + DOWN_DIR[k][0];
                    int y = j + DOWN_DIR[k][1];
                    if (0 <= x && x < m && 0 <= y && y < n) {
                        i = x;
                        j = y;
                        if (k > 0) {
                            isDown = !isDown;
                        }
                        break;
                    }
                }
            } else {
                for (int k = 0; k < DIR; k++) {
                    int x = i + UP_DIR[k][0];
                    int y = j + UP_DIR[k][1];
                    if (0 <= x && x < m && 0 <= y && y < n) {
                        i = x;
                        j = y;
                        if (k > 0) {
                            isDown = !isDown;
                        }
                        break;
                    }
                }
            }
        }
        return res;
    }
};
