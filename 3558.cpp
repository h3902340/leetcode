#include <vector>


using namespace std;


const int MOD = 1e9 + 7;
const int NMAX = 1e5;
vector<int> adj[NMAX];
int q[NMAX];
int parent[NMAX];
int dp[NMAX][2];
bool isInit = false;
static void init() {
    if (isInit) return;
    dp[1][0] = 1;
    dp[1][1] = 1;
    for (int i = 2; i < NMAX; i++) {
        dp[i][0] = (dp[i - 1][0] + dp[i - 1][1]) % MOD;
        dp[i][1] = (dp[i - 1][1] + dp[i - 1][0]) % MOD;
    }
    isInit = true;
}

class Solution {
   public:
    int assignEdgeWeights(vector<vector<int>>& edges) {
        init();
        int m = edges.size();
        int n = m + 1;
        for (int i = 0; i < n; i++) {
            adj[i].clear();
        }
        for (int i = 0; i < m; i++) {
            adj[edges[i][0] - 1].push_back(edges[i][1] - 1);
            adj[edges[i][1] - 1].push_back(edges[i][0] - 1);
        }
        int l = 0;
        int r = 1;
        q[0] = 0;
        parent[0] = -1;
        while (l < r) {
            int f = q[l++];
            int p = parent[f];
            for (auto& e : adj[f]) {
                if (e == p) continue;
                q[r++] = e;
                parent[e] = f;
            }
        }
        int d = 0;
        int leaf = q[r - 1];
        while (leaf != 0) {
            leaf = parent[leaf];
            d++;
        }
        return dp[d][1];
    }
};
