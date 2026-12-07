using namespace std;


const int N = 1e5;
const int D = 14;
vector<int> adj[N];
int memo[N][D + 1];

class Solution {
   public:
    int maximumPoints(vector<vector<int>>& edges, vector<int>& coins, int k) {
        int n = coins.size();
        for (int i = 0; i < n; i++) {
            adj[i].clear();
            for (int j = 0; j <= D; j++) {
                memo[i][j] = -1;
            }
        }
        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        return dfs(0, 0, -1, coins, k);
    }
    int dfs(int i, int d, int p, vector<int>& coins, int k) {
        if (d == D) {
            return 0;
        }
        if (memo[i][d] != -1) {
            return memo[i][d];
        }
        int w = coins[i] >> d;
        int a = w - k;
        int b = w >> 1;
        for (auto e : adj[i]) {
            if (e == p) continue;
            a += dfs(e, d, i, coins, k);
            b += dfs(e, d + 1, i, coins, k);
        }
        int res = max(a, b);
        memo[i][d] = res;
        return res;
    }
};
