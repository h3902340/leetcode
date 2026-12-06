#include "Jutil.h"
using namespace std;

#define KNRM "\x1B[0m"
#define KRED "\x1B[31m"
#define KGRN "\x1B[32m"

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

int main() {
    string problemName = "2097";
    auto begin = jtimer();
    Solution sol;
    ifstream file_in("testcases/" + problemName + "_in.txt");
    ifstream file_out("testcases/" + problemName + "_out.txt");
    bool allPass = true;
    int caseCount = 0;
    int passCount = 0;
    string line_in;
    string line_out;
    while (getline(file_in, line_in)) {
        auto grid = jread_vector2d(line_in);
        auto res = sol.validArrangement(grid);
        getline(file_out, line_out);
        auto ans = jread_vector2d(line_out);
        printf("Case %d", ++caseCount);
        if (res == ans) {
            passCount++;
            printf(" %s(PASS)", KGRN);
        } else {
            printf(" %s(WRONG)", KRED);
            allPass = false;
        }
        printf("\n%s", KNRM);
        jprint(res, "res");
        jprint(ans, "ans");
        printf("\n");
    }
    if (allPass) {
        printf("%sALL CORRECT [%d/%d]\n%s", KGRN, passCount, caseCount, KNRM);
    } else {
        printf("%sWRONG ANSWER [%d/%d]\n%s", KRED, passCount, caseCount, KNRM);
    }
    auto end = jtimer();
    jprint_time(begin, end);
    return 0;
}