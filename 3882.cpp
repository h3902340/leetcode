using namespace std;


const int MN = 1000;
const int U = 1024;
bool dp[MN][U];
class Solution {
public:
    int minCost(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        int end=m*n-1;
        for (int i = end; i >= 0; i--) {
            for (int j = 0; j < U; j++) {
                dp[i][j] = false;
            }
        }
        dp[0][grid[0][0]]=true;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (i > 0) {
                    int q = i * n + j;
                    int p = (i-1) * n + j;
                    for (int k = 0; k < U; k++) {
                        if(dp[p][k]){
                            dp[q][k^grid[i][j]]=true;
                        }
                    }
                }
                if (j > 0) {
                    int q = i * n + j;
                    int p = i * n + j-1;
                    for (int k = 0; k < U; k++) {
                        if(dp[p][k]){
                            dp[q][k^grid[i][j]]=true;
                        }
                    }
                }
            }
        }
        for(int i=0;i<U;i++){
            if(dp[end][i]){
                return i;
            }
        }
        return -1;
    }
};
