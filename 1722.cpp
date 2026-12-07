using namespace std;


const int N = 1e5;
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
class Solution {
   public:
    int minimumHammingDistance(vector<int>& source, vector<int>& target,
                               vector<vector<int>>& allowedSwaps) {
        int n = source.size();
        dsu.init(n);
        for (auto& e : allowedSwaps) {
            dsu.unite(e[0], e[1]);
        }
        vector<unordered_map<int, int>> mp(n);
        for (int i = 0; i < n; i++) {
            mp[dsu.find(i)][source[i]]++;
        }
        int match = 0;
        for (int i = 0; i < n; i++) {
            if (mp[dsu.find(i)][target[i]] > 0) {
                mp[dsu.find(i)][target[i]]--;
                match++;
            }
        }
        return n - match;
    }
};
