using namespace std;


// DSU
const int C = 1e5;
int parent[C + 1];
set<int> comps[C + 1];

bool isOff[C + 1];

class Solution {
   public:
    vector<int> processQueries(int c, vector<vector<int>>& connections,
                               vector<vector<int>>& queries) {
        for (int i = 1; i <= c; i++) {
            parent[i] = -1;
            isOff[i] = false;
            comps[i].clear();
        }
        for (auto& e : connections) {
            int u = e[0];
            int v = e[1];
            unite(u, v);
        }
        int j = 0;
        for (int i = 1; i <= c; i++) {
            int a = find(i);
            comps[a].insert(i);
        }
        int n = queries.size();
        vector<int> res;
        for (int i = 0; i < n; i++) {
            int type = queries[i][0];
            int node = queries[i][1];
            int a = find(node);
            if (type == 2) {
                comps[a].erase(node);
                isOff[node] = true;
                continue;
            }
            if (!isOff[node]) {
                res.push_back(node);
                continue;
            }
            if (comps[a].empty()) {
                res.push_back(-1);
            } else {
                res.push_back(*comps[a].begin());
            }
        }
        return res;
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
