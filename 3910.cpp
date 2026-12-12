using namespace std;


const int N = 13;
class DSU {
    int parent[N];
    int sz[N];

   public:
    void init(int n) {
        for (int i = 0; i < n; i++) {
            parent[i] = -1;
            sz[i] = 1;
        }
    }
    int find(int u) {
        int p = u;
        while (parent[p] != -1) {
            p = parent[p];
        }
        while (parent[u] != -1) {
            int tmp = parent[u];
            parent[u] = p;
            u = tmp;
        }
        return p;
    }
    void unite(int u, int v) {
        int a = find(u);
        int b = find(v);
        if (b != a) {
            if (sz[b] < sz[a]) {
                parent[b] = a;
                sz[a] += sz[b];
            } else {
                parent[a] = b;
                sz[b] += sz[a];
            }
        }
    }
};
DSU dsu;
bool adj[N][N];

class Solution {
   public:
    int evenSumSubgraphs(vector<int>& nums, vector<vector<int>>& edges) {
        int n = nums.size();
        int m = edges.size();
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                adj[i][j] = 0;
            }
        }
        for (int i = 0; i < m; i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            adj[u][v] = 1;
            adj[v][u] = 1;
        }
        int cap = 1 << n;
        int res = 0;
        for (int i = 1; i < cap; i++) {
            bool ok = true;
            dsu.init(n);
            int score = 0;
            for (int j = 0; j < n; j++) {
                if ((i & (1 << j)) == 0) {
                    continue;
                }
                score += nums[j];
                for (int k = j + 1; k < n; k++) {
                    if ((i & (1 << k)) == 0) {
                        continue;
                    }
                    if (adj[j][k]) {
                        dsu.unite(j, k);
                    }
                }
            }
            int p = -1;
            for (int j = 0; j < n; j++) {
                if ((i & (1 << j)) == 0) {
                    continue;
                }
                int a = dsu.find(j);
                if (p != -1 && p != a) {
                    ok = false;
                    break;
                }
                p = a;
            }
            if (ok && (score % 2 == 0)) {
                res++;
            }
        }
        return res;
    }
};
