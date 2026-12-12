#include <vector>


using namespace std;


#define ll long long
struct Res {
    ll v;
    int cnt;
};
const int N = 1e5;
vector<int> adj[N];
int parent[N];

class Solution {
   public:
    int minIncrease(int n, vector<vector<int>>& edges, vector<int>& cost) {
        for (int i = 0; i < n; i++) {
            adj[i].clear();
        }
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        parent[0] = -1;
        return bfs(0, cost).cnt;
    }
    Res bfs(int i, vector<int>& cost) {
        ll max = 0;
        int maxCnt = 0;
        int totalChange = adj[i].size();
        if (i != 0) {
            totalChange--;
        }
        for (auto e : adj[i]) {
            if (parent[i] == e) continue;
            parent[e] = i;
            Res a = bfs(e, cost);
            if (max < a.v) {
                max = a.v;
                maxCnt = 1;
            } else if (max == a.v) {
                maxCnt++;
            }
            totalChange += a.cnt;
        }
        totalChange -= maxCnt;
        ll maxCost = max + cost[i];
        return {maxCost, totalChange};
    }
};
