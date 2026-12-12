using namespace std;


const int N = 5e4;
class DSU {
    int parent[N];
    int sz[N];

   public:
    bool parity[N];
    void init(int n) {
        for (int i = 0; i < n; i++) {
            parent[i] = -1;
            sz[i] = 1;
            parity[i] = 0;
        }
    }
    int find(int u) {
        int p = u;
        int pa = 0;
        while (parent[p] != -1) {
            p = parent[p];
            pa ^= parity[p];
        }
        while (parent[u] != -1) {
            int tmp = parent[u];
            parity[u] ^= pa;
            pa ^= parity[tmp];
            parent[u] = p;
            u = tmp;
        }
        return p;
    }
    int unite(int u, int v, int w) {
        int a = find(u);
        int b = find(v);
        if (b != a) {
            if (sz[b] < sz[a]) {
                parent[b] = a;
                sz[a] += sz[b];
                parity[b] = parity[v] ^ parity[u] ^ w;
            } else {
                parent[a] = b;
                sz[b] += sz[a];
                parity[a] = parity[u] ^ parity[v] ^ w;
            }
        } else {
            if ((parity[u] ^ parity[v] ^ w) == 1) {
                return 0;
            }
        }
        return 1;
    }
};
DSU dsu;

class Solution {
   public:
    int numberOfEdgesAdded(int n, vector<vector<int>>& edges) {
        int m = edges.size();

        dsu.init(n);
        int res = 0;
        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];
            int w = e[2];
            res += dsu.unite(u, v, w);
        }
        return res;
    }
};
