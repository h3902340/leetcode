#include <vector>


using namespace std;


const int N = 1e2;
const int C = 26;
int dp[N][N];
int swapArr[C][C];
class Solution {
   public:
    int minOperations(string word1, string word2) {
        int n = word1.size();
        for (int l = 0; l < n; l++) {
            for (int i = 0; i + l < n; i++) {
                int a = calcOpCount(word1, word2, i, l);
                reverse(word1.begin() + i, word1.begin() + i + l + 1);
                int b = 1 + calcOpCount(word1, word2, i, l);
                reverse(word1.begin() + i, word1.begin() + i + l + 1);
                a = a < b ? a : b;
                for (int j = i; j < i + l; j++) {
                    b = dp[i][j] + dp[j + 1][i + l];
                    a = a < b ? a : b;
                }
                dp[i][i + l] = a;
            }
        }
        return dp[0][n - 1];
    }
    int calcOpCount(string &word1, string &word2, int i, int l) {
        memset(swapArr, 0, sizeof(swapArr));
        int c = 0;
        for (int j = i; j <= i + l; j++) {
            if (word1[j] == word2[j]) continue;
            int x = word1[j] - 'a';
            int y = word2[j] - 'a';
            if (swapArr[y][x] > 0) {
                swapArr[y][x]--;
                c++;
            } else {
                swapArr[x][y]++;
            }
        }
        for (int i = 0; i < C; i++) {
            for (int j = 0; j < C; j++) {
                c += swapArr[i][j];
            }
        }
        return c;
    }
};
