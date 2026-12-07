using namespace std;


class Solution {
   public:
    bool findRotation(vector<vector<int>>& mat, vector<vector<int>>& target) {
        int n = mat.size();
        int same = (1 << 4) - 1;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if ((same & 1) && mat[i][j] != target[i][j]) {
                    same ^= 1;
                }
                if ((same & (1 << 1)) && mat[i][j] != target[j][n - 1 - i]) {
                    same ^= (1 << 1);
                }
                if ((same & (1 << 2)) &&
                    mat[i][j] != target[n - 1 - i][n - 1 - j]) {
                    same ^= (1 << 2);
                }
                if ((same & (1 << 3)) && mat[i][j] != target[n - 1 - j][i]) {
                    same ^= (1 << 3);
                }
                if (!same) {
                    return false;
                }
            }
        }
        return true;
    }
};
