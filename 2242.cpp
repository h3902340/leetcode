using namespace std;


class Solution {
   public:
    int maximumScore(vector<int>& scores, vector<vector<int>>& edges) {
        int n = scores.size();
        vector<vector<int>> adj(n, vector<int>());
        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        vector<vector<int>> big3(n, vector<int>(3, -1));
        for (int u = 0; u < n; u++) {
            for (auto a : adj[u]) {
                for (int i = 0; i < 3; i++) {
                    if (big3[u][i] == -1 || scores[big3[u][i]] < scores[a]) {
                        for (int j = 2; j > i; j--) {
                            big3[u][j] = big3[u][j - 1];
                        }
                        big3[u][i] = a;
                        break;
                    }
                }
            }
        }
        int res = -1;
        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];
            if (adj[u].size() == 1 || adj[v].size() == 1) {
                continue;
            }
            int s = scores[u] + scores[v];
            int a = 0;
            int b = 0;
            if (big3[u][a] == v) {
                a++;
            }
            if (big3[v][b] == u) {
                b++;
            }
            if (big3[u][a] == big3[v][b]) {
                if (big3[u][a + 1] == v) {
                    if (big3[u][a + 2] != -1) {
                        res = max(res, s + scores[big3[u][a + 2]] +
                                           scores[big3[v][b]]);
                    }
                } else if (big3[u][a + 1] != -1) {
                    res = max(res,
                              s + scores[big3[u][a + 1]] + scores[big3[v][b]]);
                }
                if (big3[v][b + 1] == u) {
                    if (big3[v][b + 2] != -1) {
                        res = max(res, s + scores[big3[u][a]] +
                                           scores[big3[v][b + 2]]);
                    }
                } else if (big3[v][b + 1] != -1) {
                    res = max(res,
                              s + scores[big3[u][a]] + scores[big3[v][b + 1]]);
                }
            } else {
                res = max(res, s + scores[big3[u][a]] + scores[big3[v][b]]);
            }
        }
        return res;
    }
};
