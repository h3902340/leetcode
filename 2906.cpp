using namespace std;


#define ll long long
const int MOD = 12345;
int mul(int a, int b) { return (ll)a * b % MOD; }
class Solution {
   public:
    vector<vector<int>> constructProductMatrix(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int pre = 1;
        int suf = 1;
        vector<vector<int>> p(m, vector<int>(n, 1));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                p[i][j] = mul(p[i][j], pre);
                p[m - 1 - i][n - 1 - j] = mul(p[m - 1 - i][n - 1 - j], suf);
                pre = mul(pre, grid[i][j]);
                suf = mul(suf, grid[m - 1 - i][n - 1 - j]);
            }
        }
        return p;
    }
};
