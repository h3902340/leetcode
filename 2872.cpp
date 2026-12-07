using namespace std;


const int N = 3e4;
vector<int> adj[N];
int st[N];
int vis[N];

class Solution {
   public:
    int maxKDivisibleComponents(int n, vector<vector<int>>& edges,
                                vector<int>& values, int k) {
        int m = edges.size();
        for (int i = 0; i < n; i++) {
            adj[i].clear();
            vis[i] = 0;
        }
        for (int i = 0; i < m; i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        st[0] = 0;
        vis[0] = 1;
        int i = 0;
        int j = 1;
        while (i < j) {
            int t = st[i++];
            for (auto& c : adj[t]) {
                if (vis[c]) {
                    c = -1;
                    continue;
                }
                st[j++] = c;
                vis[c] = 1;
            }
        }
        int res = 0;
        for (int l = j - 1; l >= 0; l--) {
            int a = st[l];
            long long sum = values[a];
            for (auto& c : adj[a]) {
                if (c == -1) {
                    continue;
                }
                sum += vis[c];
            }
            sum %= k;
            vis[a] = sum;
            if (sum == 0) {
                res++;
            }
        }
        return res;
    }
};
