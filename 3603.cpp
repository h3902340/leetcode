using namespace std;


// TODO: use dp instead
#define ll long long

class Solution {
   public:
    vector<vector<ll>> memo;
    long long minCost(int m, int n, vector<vector<int>>& waitCost) {
        memo = vector<vector<ll>>(m, vector<ll>(n, -1));
        ll res = dfs(0, 0, m, n, waitCost);
        res = res - waitCost[0][0] - waitCost[m - 1][n - 1];
        return res;
    }
    ll dfs(int i, int j, int m, int n, vector<vector<int>>& waitCost) {
        if (memo[i][j] != -1) {
            return memo[i][j];
        }
        ll cost = (i + 1) * (j + 1) + waitCost[i][j];
        if (i == m - 1 && j == n - 1) {
            memo[i][j] = cost;
            return cost;
        }
        ll res = __LONG_LONG_MAX__;
        if (j + 1 < n) {
            ll right = cost + dfs(i, j + 1, m, n, waitCost);
            res = min(res, right);
        }
        if (i + 1 < m) {
            ll down = cost + dfs(i + 1, j, m, n, waitCost);
            res = min(res, down);
        }
        memo[i][j] = res;
        return res;
    }
};
