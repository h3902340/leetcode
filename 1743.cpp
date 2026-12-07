using namespace std;


const int N = 1e5;
const int U = 1e5;
const int T = (U << 1) + 1;
int deg[N + 1];
int nei[N + 1];
int inv[N + 1];
int mp[T];

class Solution {
   public:
    vector<int> restoreArray(vector<vector<int>>& adjacentPairs) {
        int m = adjacentPairs.size();
        int n = m + 1;
        int k = 1;
        for (int i = 0; i < m; i++) {
            int u = adjacentPairs[i][0] + U;
            int v = adjacentPairs[i][1] + U;
            if (mp[u] == 0) {
                mp[u] = k;
                inv[k] = u;
                k++;
            }
            if (mp[v] == 0) {
                mp[v] = k;
                inv[k] = v;
                k++;
            }
            u = mp[u];
            v = mp[v];
            deg[u]++;
            deg[v]++;
            nei[u] ^= v;
            nei[v] ^= u;
        }
        int i = 1;
        for (; i <= n; i++) {
            if (deg[i] == 1) {
                break;
            }
        }
        vector<int> res(n);
        for (int j = 0; j < n; j++) {
            res[j] = inv[i] - U;
            mp[inv[i]] = 0;
            int p = nei[i];
            nei[i] = 0;
            nei[p] ^= i;
            i = p;
            deg[j] = 0;
        }
        nei[0] = 0;
        return res;
    }
};
