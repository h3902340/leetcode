#include <vector>


using namespace std;


const int NMAX = 5e4;
vector<int> adj[NMAX];
long long sums[NMAX];
long long mins[NMAX];
long long maxs[NMAX];
int parent[NMAX];
int levels[NMAX];

class Solution {
   public:
    long long subtreeInversionSum(vector<vector<int>>& edges, vector<int>& nums,
                                  int k) {
        int n = nums.size();
        int m = edges.size();
        for (int i = 0; i < n; i++) {
            adj[i].clear();
        }
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        levels[0] = 0;
        parent[0] = -1;
        bfs(0, 1);
        for (int l = n - 1; l >= 0; l--) {
            int node = levels[l];
            sums[node] = nums[node];
            for (auto& c : adj[node]) {
                sums[node] += sums[c];
            }
            mins[node] = -sums[node];
            maxs[node] = -sums[node];
        }
        for (int l = n - 1; l >= 0; l--) {
            int node = levels[l];
            long long max = nums[node];
            long long min = nums[node];
            for (auto& c : adj[node]) {
                max += maxs[c];
                min += mins[c];
            }
            if (maxs[node] < max) {
                maxs[node] = max;
            }
            if (mins[node] > min) {
                mins[node] = min;
            }
            int p = parent[node];
            for (int i = 1; i < k; i++) {
                if (p == -1) break;
                p = parent[p];
            }
            if (p != -1) {
                maxs[p] += sums[node] - mins[node];
                mins[p] += sums[node] - maxs[node];
            }
        }
        return maxs[0];
    }

   private:
    void bfs(int i, int j) {
        while (i < j) {
            int f = levels[i++];
            int p = parent[f];
            for (int k = adj[f].size() - 1; k >= 0; k--) {
                int c = adj[f][k];
                if (c == p) {
                    adj[f].erase(adj[f].begin() + k);
                    continue;
                }
                levels[j++] = c;
                parent[c] = f;
            }
        }
    }
};
