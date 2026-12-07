using namespace std;


class Solution {
   public:
    int minDeletionSize(vector<string>& strs) {
        int n = strs.size();
        int m = strs[0].size();
        int res = 0;
        int pre = -1;
        for (int i = 0; i < m; i++) {
            bool satisfied = true;
            for (int j = 1; j < n; j++) {
                if (pre != -1) {
                    if (strs[j - 1][pre] == 0) {
                        continue;
                    }
                }
                if (strs[j][i] > strs[j - 1][i]) {
                    strs[j - 1][i] = 0;
                } else if (strs[j][i] < strs[j - 1][i]) {
                    res++;
                    satisfied = false;
                    break;
                }
            }
            if (satisfied) {
                if (pre == -1) {
                    pre = i;
                } else {
                    for (int j = 0; j < n; j++) {
                        if (strs[j][i] == 0) {
                            strs[j][pre] = 0;
                        }
                    }
                }
            }
        }
        return res;
    }
};
