using namespace std;


const int N = 1e5;
int parent[N];
int sz[N];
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
        parent[b] = a;
        sz[a] += sz[b];
        sz[b] = 0;
    }
}
void init(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
        sz[i] = 1;
    }
}
class Solution {
   public:
    int maxActivated(vector<vector<int>>& points) {
        int n = points.size();
        init(n);
        unordered_map<int, int> x;
        unordered_map<int, int> y;
        for (int i = 0; i < n; i++) {
            if (x.count(points[i][0])) {
                unite(x[points[i][0]], i);
            } else {
                x[points[i][0]] = i;
            }
            if (y.count(points[i][1])) {
                unite(y[points[i][1]], i);
            } else {
                y[points[i][1]] = i;
            }
        }
        int mx1 = 0;
        int mx2 = 0;
        for (int i = 0; i < n; i++) {
            if (mx1 < sz[i]) {
                mx2 = mx1;
                mx1 = sz[i];
            } else if (mx2 < sz[i]) {
                mx2 = sz[i];
            }
        }
        return mx1 + mx2 + 1;
    }
};
