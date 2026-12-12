using namespace std;


const int N = 1e5;
int deg[N];
int nei[N];
int topo[N];

class Solution {
   public:
    vector<int> maxSubgraphScore(int n, vector<vector<int>>& edges,
                                 vector<int>& good) {
        int m = edges.size();
        for (int i = 0; i < n; i++) {
            if (good[i] == 0) {
                good[i] = -1;
            }
        }
        for (int i = 0; i < m; i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            deg[u]++;
            deg[v]++;
            nei[u] ^= v;
            nei[v] ^= u;
        }
        int j = 0;
        for (int i = 0; i < n; i++) {
            int a = i;
            while (deg[a] == 1) {
                topo[j++] = a;
                int p = nei[a];
                nei[p] ^= a;
                deg[p]--;
                deg[a] = 0;
                if (good[a] > 0) {
                    good[p] += good[a];
                }
                a = p;
            }
        }
        j--;
        for (; j >= 0; j--) {
            int x = topo[j];
            int p = nei[x];
            nei[x] = 0;
            good[x] += max(0, good[p] - max(0, good[x]));
        }
        return good;
    }
};
