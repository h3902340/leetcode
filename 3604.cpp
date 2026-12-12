using namespace std;


struct Data {
    int v;
    int i;
};
struct Edge {
    int v;
    int start;
    int end;
};
const int N = 1e5;
vector<Edge> adj[N];
int dis[N];
bool vis[N];

class Solution {
   public:
    int minTime(int n, vector<vector<int>>& edges) {
        for (int i = 0; i < n; i++) {
            adj[i].clear();
            dis[i] = -1;
            vis[i] = false;
        }
        for (auto& e : edges) {
            int u = e[0];
            int v = e[1];
            int start = e[2];
            int end = e[3];
            adj[u].push_back({v, start, end});
        }
        auto cmp = [&](Data a, Data b) { return a.v > b.v; };
        priority_queue<Data, vector<Data>, decltype(cmp)> pq(cmp);
        dis[0] = 0;
        pq.push({0, 0});
        while (!pq.empty()) {
            Data t = pq.top();
            pq.pop();
            if (vis[t.i]) {
                continue;
            }
            vis[t.i] = true;
            for (auto& e : adj[t.i]) {
                if (t.v > e.end) continue;
                int a = t.v;
                if (a < e.start) {
                    a = e.start;
                }
                a++;
                if (dis[e.v] == -1 || dis[e.v] > a) {
                    dis[e.v] = a;
                    pq.push({a, e.v});
                }
            }
        }
        return dis[n - 1];
    }
};
