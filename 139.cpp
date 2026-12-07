#include <unordered_set>
#include <vector>


using namespace std;


const int N = 1000;
int memo[N];
unordered_set<string> se;

class Solution {
   public:
    bool wordBreak(string s, vector<string>& wordDict) {
        se.clear();
        int n = s.size();
        for (int i = 0; i < n; i++) {
            memo[i] = -1;
        }
        for (auto& w : wordDict) {
            se.insert(w);
        }
        return dfs(0, n, s);
    }
    bool dfs(int i, int n, string s) {
        if (i == n) {
            return true;
        }
        if (memo[i] != -1) {
            return memo[i];
        }
        for (int j = 1; i + j <= n; j++) {
            if (se.count(s.substr(i, j))) {
                bool res = dfs(i + j, n, s);
                if (res) {
                    memo[i] = true;
                    return true;
                }
            }
        }
        memo[i] = false;
        return false;
    }
};
