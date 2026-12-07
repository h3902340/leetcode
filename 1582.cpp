using namespace std;


class Solution {
   public:
    int numSpecial(vector<vector<int>>& mat) {
        int m = mat.size();
        int n = mat[0].size();
        int res = 0;
        for (int i = 0; i < m; i++) {
            int idx = -1;
            for (int j = 0; j < n; j++) {
                if (mat[i][j] == 1) {
                    if (idx == -1) {
                        idx = j;
                    } else {
                        idx = -1;
                        break;
                    }
                }
            }
            if (idx != -1) {
                int idx2 = -1;
                for (int j = 0; j < m; j++) {
                    if (mat[j][idx] == 1) {
                        if (idx2 == -1) {
                            idx2 = j;
                        } else {
                            idx2 = -1;
                            break;
                        }
                    }
                }
                if (idx2 != -1) {
                    res++;
                }
            }
        }
        return res;
    }
};
