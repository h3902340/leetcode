#include <vector>


using namespace std;


const int NMAX = 22;
struct Data {
    int mask;
    int value;
    int count;
};
vector<int> adj[NMAX];
Data s[1 << NMAX];
int q[NMAX];
int deg[NMAX];
int ancestor[NMAX];
int memo[1 << NMAX];

class Solution {
   public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        // switch to Greedy
        if (edges.size() == 0) {
            int res = 0;
            sort(score.begin(), score.end());
            for (int i = 0; i < n; i++) {
                res += (i + 1) * score[i];
            }
            return res;
        }
        if (n == 1) {
            return score[0];
        }
        for (int i = 0; i < n; i++) {
            adj[i].clear();
            deg[i] = 0;
            ancestor[i] = 0;
        }
        int cap = 1 << n;
        for (int i = 0; i < cap; i++) {
            memo[i] = 0;
        }
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            deg[e[1]]++;
            ancestor[e[1]] |= (1 << e[0]);
        }
        int l = 0;
        int r = 0;
        for (int i = 0; i < n; i++) {
            if (deg[i] == 0) {
                Data node;
                node.mask = 1 << i;
                node.value = score[i];
                node.count = 1;
                s[r] = node;
                q[r] = i;
                r++;
            }
        }
        int rold = r;
        while (l < r) {
            int f = q[l++];
            for (auto e : adj[f]) {
                ancestor[e] |= ancestor[f];
                deg[e]--;
                if (deg[e] == 0) {
                    q[r++] = e;
                }
            }
        }
        r = rold;
        while (r > 0) {
            Data f = s[--r];
            for (int i = 0; i < n; i++) {
                int m = 1 << i;
                if (f.mask & m) continue;
                if ((f.mask | ancestor[i]) != f.mask) continue;
                int mask = f.mask | m;
                int count = f.count + 1;
                int value = f.value + score[i] * count;
                if (memo[mask] >= value) continue;
                memo[mask] = value;
                if (mask == cap - 1) continue;
                Data node;
                node.mask = mask;
                node.value = value;
                node.count = count;
                s[r++] = node;
            }
        }
        return memo[cap - 1];
    }
};
