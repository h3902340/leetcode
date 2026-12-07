using namespace std;


#define ll long long
class Solution {
   public:
    long long maxMatrixSum(vector<vector<int>>& matrix) {
        int n = matrix.size();
        ll res = 0;
        int mn = INT32_MAX;
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (matrix[i][j] < 0) {
                    cnt++;
                }
                int a = abs(matrix[i][j]);
                res += a;
                mn = min(mn, a);
            }
        }
        if (cnt & 1) {
            return res - (mn << 1);
        }
        return res;
    }
};
