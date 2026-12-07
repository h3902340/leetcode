#include <vector>


using namespace std;


const int NMAX = 1e3;
int dp[NMAX];
int pre[NMAX];

class Solution {
   public:
    vector<string> getWordsInLongestSubsequence(vector<string>& words,
                                                vector<int>& groups) {
        int n = words.size();
        int maxIndex = -1;
        for (int i = 0; i < n; i++) {
            int max = 0;
            pre[i] = -1;
            for (int j = 0; j < i; j++) {
                if (groups[i] == groups[j]) continue;
                if (words[i].size() != words[j].size()) continue;
                int dis = 0;
                for (int k = 0; k < words[i].size(); k++) {
                    if (words[i][k] != words[j][k]) dis++;
                    if (dis == 2) break;
                }
                if (dis == 1) {
                    if (max < dp[j]) {
                        max = dp[j];
                        pre[i] = j;
                    }
                }
            }
            dp[i] = max + 1;
            if (maxIndex == -1 || dp[maxIndex] < dp[i]) {
                maxIndex = i;
            }
        }
        int j = dp[maxIndex];
        vector<string> res(j);
        j--;
        for (; j >= 0; j--) {
            res[j] = words[maxIndex];
            maxIndex = pre[maxIndex];
        }
        return res;
    }
};
