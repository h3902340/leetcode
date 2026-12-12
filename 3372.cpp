#include <vector>


using namespace std;


const int NMAX = 1000;
vector<int> adj1[NMAX];
vector<int> adj2[NMAX];
int q[NMAX];
int parent[NMAX];
int depth[NMAX];

class Solution {
   public:
    vector<int> maxTargetNodes(vector<vector<int>>& edges1,
                               vector<vector<int>>& edges2, int k) {
        int n = edges1.size() + 1;
        int m = edges2.size() + 1;
        for (int i = 0; i < n; i++) {
            adj1[i].clear();
        }
        for (int i = 0; i < m; i++) {
            adj2[i].clear();
        }
        for (auto e : edges1) {
            adj1[e[0]].push_back(e[1]);
            adj1[e[1]].push_back(e[0]);
        }
        for (auto e : edges2) {
            adj2[e[0]].push_back(e[1]);
            adj2[e[1]].push_back(e[0]);
        }
        int max = 0;
        if (k > 0) {
            for (int i = 0; i < m; i++) {
                int cur = calcTarget(adj2, m, k - 1, i);
                if (max < cur) {
                    max = cur;
                }
            }
        }
        vector<int> res(n);
        for (int i = 0; i < n; i++) {
            res[i] = calcTarget(adj1, n, k, i) + max;
        }
        return res;
    }

   private:
    int calcTarget(vector<int> adj[NMAX], int n, int k, int i) {
        int l = 0;
        int r = 0;
        q[r++] = i;
        parent[i] = -1;
        depth[i] = 0;
        while (l < r) {
            int f = q[l++];
            if (depth[f] == k) continue;
            for (auto& e : adj[f]) {
                if (e == parent[f]) continue;
                q[r++] = e;
                parent[e] = f;
                depth[e] = depth[f] + 1;
            }
        }
        return r;
    }
};
