using namespace std;


const int N = 100;
int parent[N];
int find(int u) {
    int p = u;
    while (parent[p] >= 0) {
        p = parent[p];
    }
    while (parent[u] >= 0) {
        int tmp = parent[u];
        parent[u] = p;
        u = tmp;
    }
    return p;
}
void unite(int u, int v) {
    int a = find(u);
    int b = find(v);
    parent[a] += parent[b];
    parent[b] = a;
}
void init(int n) {
    for (int i = 0; i < n; i++) {
        parent[i] = -1;
    }
}

class Solution {
   public:
    int maximizeSquareHoleArea(int n, int m, vector<int>& hBars,
                               vector<int>& vBars) {
        int x = hBars.size();
        int y = vBars.size();
        int mxa = f(hBars, x);
        int mxb = f(vBars, y);
        int res = min(mxa, mxb) + 1;
        res *= res;
        return res;
    }
    int f(vector<int>& bars, int x) {
        unordered_map<int, int> mp;
        init(x);
        int mx = 1;
        for (int i = 0; i < x; i++) {
            mp[bars[i]] = i;
            if (mp.count(bars[i] - 1)) {
                unite(i, mp[bars[i] - 1]);
            }
            if (mp.count(bars[i] + 1)) {
                unite(i, mp[bars[i] + 1]);
            }
            int a = -parent[i];
            if (mx < a) {
                mx = a;
            }
        }
        return mx;
    }
};
