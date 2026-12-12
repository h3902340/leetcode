using namespace std;


struct Data {
    int u;
    int v;
    int s;
};
const int N = 1e5;
int parent[N];

class Solution {
   public:
    int maxStability(int n, vector<vector<int>>& edges, int k) {
        memset(parent, -1, sizeof(parent));
        auto cmp = [&](Data a, Data b) { return a.s < b.s; };
        priority_queue<Data, vector<Data>, decltype(cmp)> pq(cmp);
        int cnt = 0;
        int min = INT32_MAX;
        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];
            int s = e[2];
            int m = e[3];
            if (m) {
                int pu = find(u);
                int pv = find(v);
                if (pu == pv) {
                    return -1;
                }
                parent[pv] = pu;
                if (min > s) {
                    min = s;
                }
                cnt++;
                if (cnt == n) {
                    return -1;
                }
            } else {
                pq.push({u, v, s});
            }
        }
        if (cnt == n - 1) {
            return min;
        }
        while (!pq.empty()) {
            Data t = pq.top();
            pq.pop();
            int pu = find(t.u);
            int pv = find(t.v);
            if (pu == pv) {
                continue;
            }
            parent[pv] = pu;
            if (k >= n - 1 - cnt) {
                t.s <<= 1;
                k--;
            }
            if (min > t.s) {
                min = t.s;
            }
            cnt++;
            if (cnt == n - 1) {
                return min;
            }
        }
        return -1;
    }
    int find(int a) {
        while (parent[a] != -1) {
            a = parent[a];
        }
        return a;
    }
};
