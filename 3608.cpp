using namespace std;


const int N = 1e5;
int parent[N];

class Solution {
   public:
    int minTime(int n, vector<vector<int>> &edges, int k) {
        for (int i = 0; i < n; i++) {
            parent[i] = -1;
        }
        auto cmp = [](vector<int> &a, vector<int> &b) { return a[2] < b[2]; };
        sort(edges.begin(), edges.end(), cmp);
        int cnt = n;
        int m = edges.size();
        int i = m - 1;
        for (; i >= 0; i--) {
            int u = edges[i][0];
            int v = edges[i][1];
            int a = find(u);
            int b = find(v);
            if (a != b) {
                unite(a, b);
                cnt--;
                if (cnt < k) {
                    break;
                }
            }
        }
        if (i == -1) {
            return 0;
        }
        return edges[i][2];
    }
    // DSU
    void unite(int u, int v) {
        int a = find(u);
        int b = find(v);
        if (b != a) {
            parent[b] = a;
        }
    }
    int find(int u) {
        int p = u;
        while (parent[p] != -1) {
            p = parent[p];
        }
        // collapsing
        while (parent[u] != -1) {
            int tmp = parent[u];
            parent[u] = p;
            u = tmp;
        }
        return p;
    }
};
