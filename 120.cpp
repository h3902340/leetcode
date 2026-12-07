using namespace std;


struct Res {
    int sum;
    vector<int> path;
};
class Solution {
   public:
    int minimumTotal(vector<vector<int>>& t) {
        int n = t.size();
        for (int i = n - 2; i >= 0; i--) {
            int m = t[i].size();
            for (int j = 0; j < m; j++) {
                t[i][j] += min(t[i + 1][j], t[i + 1][j + 1]);
            }
        }
        return t[0][0];
    }
    Res minimumTotal2(vector<vector<int>>& t) {
        int n = t.size();
        for (int i = n - 2; i >= 0; i--) {
            for (int j = 0; j <= i; j++) {
                if (t[i + 1][j] > t[i + 1][j + 1]) {
                    t[i][j] += t[i + 1][j + 1];
                    t[i + 1][j] = INT32_MAX;
                } else {
                    t[i][j] += t[i + 1][j];
                    t[i + 1][j] = INT32_MIN;
                }
            }
        }
        vector<int> path(n);
        path[0] = 0;
        int k = 0;
        for (int i = 1; i < n; i++) {
            if (t[i][k] == INT32_MAX) {
                path[i] = ++k;
            } else {
                path[i] = k;
            }
        }
        return {t[0][0], path};
    }
};
