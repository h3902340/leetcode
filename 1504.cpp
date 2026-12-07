using namespace std;


struct Data {
    int j;
    int h;
    int total;
};
const int N = 150;
const Data NIL = {-1, 0, 0};
Data st[N];

class Solution {
   public:
    int numSubmat(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        int res = 0;
        int c = 0;
        for (int j = 0; j < n; j++) {
            if (mat[0][j] == 0) {
                c = 0;
            } else {
                c++;
                res += c;
            }
        }
        for (int i = 1; i < m; i++) {
            int top = -1;
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 1) {
                    mat[i][j] += mat[i - 1][j];
                }
                while (top >= 0 && st[top].h > mat[i][j]) {
                    top--;
                }
                Data left = NIL;
                if (top >= 0) {
                    left = st[top];
                }
                int total = (j - left.j) * mat[i][j] + left.total;
                res += total;
                st[++top] = {j, mat[i][j], total};
            }
        }
        return res;
    }
};
