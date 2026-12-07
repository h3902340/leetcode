using namespace std;


const vector<int> EMPTY = {};
const int N = 1e5;
int parent[N + 1];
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
        parent[a] = b;
    }
}
void init(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
    }
}

class Solution {
   public:
    vector<int> avoidFlood(vector<int>& rains) {
        int n = rains.size();
        init(n);
        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            int lake = rains[i];
            if (lake == 0) {
                rains[i] = 1;
                continue;
            }
            rains[i] = -1;
            if (mp.count(lake)) {
                int idx = mp[lake];
                int z = find(idx);
                if (z >= i) {
                    return EMPTY;
                }
                rains[z] = lake;
                unite(z, z + 1);
            }
            mp[lake] = i;
            unite(i, i + 1);
        }
        return rains;
    }
};
