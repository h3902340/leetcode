#include <unordered_set>
#include <vector>


using namespace std;


const int MOD = 1e9 + 7;
const int N = 500;
const int D = 10;
const int MASK = 1 << D;
vector<int> adj[N];
int dp[MASK];
bool isGood[N];
int takenMask[N];
int dfsOrder[N];
int subtreeSize[N];

// time: O(N^2 * 2^D), space: O(N+2^D)
class Solution {
   public:
    vector<int> val;
    vector<unordered_set<int>> digit;
    int goodSubtreeSum(vector<int>& vals, vector<int>& par) {
        int n = vals.size();
        for (int i = 0; i < n; i++) {
            adj[i].clear();
        }
        for (int i = 0; i < n; i++) {
            if (par[i] != -1) {
                adj[par[i]].push_back(i);
            }
        }
        for (int i = 0; i < n; i++) {
            check(i, vals[i]);
        }
        int sum = 0;
        int idx = 0;
        dfs(0, idx);
        for (int i = 0; i < n; i++) {
            sum += calc(i, vals);
            if (sum >= MOD) {
                sum -= MOD;
            }
        }
        return sum;
    }
    int dfs(int i, int& idx) {
        dfsOrder[idx] = i;
        int& size = subtreeSize[idx];
        size = 1;
        for (auto e : adj[i]) {
            idx++;
            size += dfs(e, idx);
        }
        return size;
    }
    int calc(int idx, vector<int>& vals) {
        for (int j = 0; j < MASK; j++) {
            dp[j] = -1;
        }
        dp[0] = 0;
        int end = idx + subtreeSize[idx];
        for (; idx < end; idx++) {
            int i = dfsOrder[idx];
            if (!isGood[i]) continue;
            // this works like this: ...... --> ..A.... --> ..A..B..(A|B)... -->
            // ..A..B..C..(A|B)..(A|C)..(B|C)..(A|B|C)...
            for (int j = 0; j < MASK; j++) {
                if (dp[j] != -1 && !(j & takenMask[i])) {
                    int m = j | takenMask[i];
                    dp[m] = max(dp[m], dp[j] + vals[i]);
                }
            }
        }
        int res = 0;
        for (int j = 0; j < MASK; j++) {
            if (res < dp[j]) {
                res = dp[j];
            }
        }
        return res;
    }
    void check(int i, int a) {
        takenMask[i] = 0;
        while (a > 0) {
            int m = 1 << (a % 10);
            if (takenMask[i] & m) {
                isGood[i] = false;
                return;
            }
            takenMask[i] |= m;
            a /= 10;
        }
        isGood[i] = true;
    }
};
