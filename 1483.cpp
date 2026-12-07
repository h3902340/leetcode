#include <vector>


using namespace std;


const int N = 5e4;
const int LOGN = 16;
int dp[N][LOGN];

class TreeAncestor {
   public:
    int lgn;
    TreeAncestor(int n, vector<int>& parent) {
        for (int i = 0; i < n; i++) {
            dp[i][0] = parent[i];
        }
        lgn = log2(n) + 1;
        int k = 1;
        for (int j = 1; j < lgn; j++) {
            for (int i = 0; i < n; i++) {
                if (dp[i][j - 1] == -1) {
                    dp[i][j] = -1;
                } else {
                    dp[i][j] = dp[dp[i][j - 1]][j - 1];
                }
            }
            k <<= 1;
        }
    }

    int getKthAncestor(int node, int k) {
        for (int i = lgn - 1; i >= 0; i--) {
            if (k & (1 << i)) {
                node = dp[node][i];
                if (node == -1) break;
            }
        }
        return node;
    }
};

// Case 1
