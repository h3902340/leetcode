using namespace std;


const int N = 1e5;
int deg[N];
int nei[N];
int eIdx[N];
void init(int n) {
    for (int i = 0; i < n; i++) {
        nei[i] = 0;
        eIdx[i] = 0;
    }
}

class Solution {
   public:
    vector<int> minimumFlips(int n, vector<vector<int>>& edges, string start,
                             string target) {
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (start[i] == '1') {
                cnt++;
            }
            if (target[i] == '1') {
                cnt--;
            }
        }
        if (cnt & 1) {
            return {-1};
        }
        int m = edges.size();
        init(n);
        for (int i = 0; i < m; i++) {
            int u = edges[i][0];
            int v = edges[i][1];
            deg[u]++;
            deg[v]++;
            nei[u] ^= v;
            nei[v] ^= u;
            eIdx[u] ^= i;
            eIdx[v] ^= i;
        }
        vector<int> res;
        int j = 0;
        for (int i = 0; i < n; i++) {
            int a = i;
            while (deg[a] == 1) {
                int p = nei[a];
                if (start[a] != target[a]) {
                    start[p] = start[p] == '0' ? '1' : '0';
                    res.push_back(eIdx[a]);
                }
                nei[p] ^= a;
                eIdx[p] ^= eIdx[a];
                deg[p]--;
                deg[a] = 0;
                a = p;
            }
        }
        sort(begin(res), end(res));
        return res;
    }
};
