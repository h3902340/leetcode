using namespace std;


class Solution {
   public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        int n = pairs.size();
        unordered_map<int, int> cnt;
        unordered_map<int, vector<int>> adj;
        for (int i = 0; i < n; i++) {
            int a = pairs[i][0];
            int b = pairs[i][1];
            cnt[a]++;
            cnt[b]--;
            adj[a].push_back(b);
        }
        int s = pairs[0][0];
        for (auto& it : cnt) {
            if (it.second == 1) {
                s = it.first;
                break;
            }
        }
        vector<int> step;
        dfs(adj, step, s);
        vector<vector<int>> res;
        int k = step.size();
        for (int i = k - 1; i >= 1; i--) {
            res.push_back({step[i], step[i - 1]});
        }
        return res;
    }
    void dfs(unordered_map<int, vector<int>>& adj, vector<int>& step, int s) {
        while (!adj[s].empty()) {
            int t = adj[s].back();
            adj[s].pop_back();
            dfs(adj, step, t);
        }
        step.push_back(s);
    }
};
