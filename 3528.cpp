#include <vector>


using namespace std;


// The problem is not clear enough. For conversions = [[0,2,6],[1,2,3]] seems to be a valid testcase, yet many solutions
// do not account for this case. The problem doesn't allow the conversions that are in the opposite directions, but doesn't
// clarify what the "opposite direction" means.
struct Data {
    int node;
    int v;
};
struct Q {
    int node;
    int parent;
};
const int MOD = 1000000007;
const int NMAX = 1e5;
vector<Data> adj[NMAX];
Q q[NMAX];
class Solution {
   public:
    vector<int> baseUnitConversions(vector<vector<int>>& conversions) {
        int n = conversions.size() + 1;
        for (int i = 0; i < n; i++) {
            adj[i].clear();
        }
        vector<int> res(n);
        res[0] = 1;
        for (auto c : conversions) {
            adj[c[0]].push_back({c[1], c[2]});
            adj[c[1]].push_back({c[0], -c[2]});
        }
        int i = 0;
        int j = 1;
        q[0] = {0, -1};
        while (i < j) {
            Q f = q[i++];
            for (auto e : adj[f.node]) {
                if (e.node == f.parent) continue;
                if (e.v > 0) {
                    res[e.node] = (long long)res[f.node] * e.v % MOD;
                } else {
                    res[e.node] = res[f.node] / -e.v;
                }
                q[j++] = {e.node, f.node};
            }
        }
        return res;
    }
};
