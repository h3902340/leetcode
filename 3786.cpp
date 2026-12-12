using namespace std;


#define ll long long
const int N = 1e5;
const int M = N - 1;
const int G = 20;
int p[N];
int q[N];
int total[G];
int cnt[N];
// CSR Graph
int to[M << 1];
int nxt[M << 1];
int head[N];
int eCnt;
void addEdge(int u, int v) {
    to[eCnt] = v;
    nxt[eCnt] = head[u];
    head[u] = eCnt++;
}

class Solution {
public:
    long long interactionCosts(int n, vector<vector<int>>& edges,
                               vector<int>& group) {
        int m = edges.size();
        for (int i = 0; i < G; i++) {
            total[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            head[i] = -1;
            group[i]--;
            total[group[i]]++;
        }
        eCnt = 0;
        for (int i = 0; i < m; i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            addEdge(u, v);
            addEdge(v, u);
        }
        q[0] = 0;
        p[0] = -1;
        int f = 0;
        int b = 1;
        while (f < b) {
            int t = q[f++];
            for (int i = head[t]; i != -1; i = nxt[i]) {
                int c = to[i];
                if (c == p[t]) {
                    continue;
                }
                q[b++] = c;
                p[c] = t;
            }
        }
        ll res = 0;
        for (int j = 0; j < G; j++) {
            if (total[j] < 2) {
                continue;
            }
            for (int i = n - 1; i >= 1; i--) {
                int a = q[i];
                cnt[a] = 0;
                if (j == group[a]) {
                    cnt[a] = 1;
                }
                for (int i = head[a]; i != -1; i = nxt[i]) {
                    int c = to[i];
                    if (c == p[a]) {
                        continue;
                    }
                    cnt[a] += cnt[c];
                }
                if (cnt[a] > 0) {
                    res += (ll)cnt[a] * (total[j] - cnt[a]);
                }
            }
        }
        return res;
    }
};
