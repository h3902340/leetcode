using namespace std;


class Solution {
   public:
    int countSquares(vector<vector<int>>& matrix) {
        int m = matrix.size();
        int n = matrix[0].size();
        int res = matrix[0][0];
        for (int i = 1; i < m; i++) {
            res += matrix[i][0];
        }
        for (int j = 1; j < n; j++) {
            res += matrix[0][j];
        }
        for (int i = 1; i < m; i++) {
            for (int j = 1; j < n; j++) {
                if (matrix[i][j] == 0) {
                    continue;
                }
                int a = min(matrix[i - 1][j], matrix[i][j - 1]);
                a = min(a, matrix[i - 1][j - 1]);
                matrix[i][j] = a + 1;
                res += matrix[i][j];
            }
        }
        return res;
    }
};
