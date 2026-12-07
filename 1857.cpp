#include <vector>


using namespace std;


const int NMAX = 1e5;
const int COLORMAX = 26;
vector<int> parent[NMAX];
int dp[NMAX][COLORMAX];
int outDeg[NMAX];
int q[NMAX];

class Solution {
   public:
    int largestPathValue(string colors, vector<vector<int>>& edges) {
        int n = colors.size();
        int m = edges.size();
        unordered_map<int, int> map;
        int colorSize = 0;
        for (int i = 0; i < n; i++) {
            parent[i].clear();
            outDeg[i] = 0;
            if (!map.count(colors[i])) {
                map[colors[i]] = colorSize++;
            }
        }
        for (auto& e : edges) {
            parent[e[1]].push_back(e[0]);
            outDeg[e[0]]++;
        }
        int l = 0;
        int r = 0;
        for (int i = 0; i < n; i++) {
            if (outDeg[i] == 0) {
                q[r++] = i;
            }
            for (int j = 0; j < colorSize; j++) {
                dp[i][j] = 0;
            }
        }
        int maxAll = -1;
        while (l < r) {
            int f = q[l++];
            dp[f][map[colors[f]]]++;
            for (int j = 0; j < colorSize; j++) {
                if (maxAll < dp[f][j]) {
                    maxAll = dp[f][j];
                }
            }
            for (auto& e : parent[f]) {
                outDeg[e]--;
                m--;
                if (outDeg[e] == 0) {
                    q[r++] = e;
                }
                for (int j = 0; j < colorSize; j++) {
                    if (dp[e][j] < dp[f][j]) {
                        dp[e][j] = dp[f][j];
                    }
                }
            }
        }
        if (m > 0) {
            return -1;
        }
        return maxAll;
    }
};
