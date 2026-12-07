#include <vector>


using namespace std;


int fre[123];
bool isGoal[123];
class Solution {
   public:
    string minWindow(string s, string t) {
        int m = s.size();
        int n = t.size();
        memset(fre, 0, sizeof(fre));
        memset(isGoal, false, sizeof(isGoal));
        int goal = 0;
        for (auto &e : t) {
            if (fre[e] == 0) {
                isGoal[e] = true;
                goal++;
            }
            fre[e]++;
        }
        int i = 0;
        int imin = 0;
        int lmin = -1;
        for (int j = 0; j < m; j++) {
            if (isGoal[s[j]]) {
                fre[s[j]]--;
                if (fre[s[j]] == 0) {
                    goal--;
                }
            }
            while (goal == 0) {
                if (isGoal[s[i]]) {
                    fre[s[i]]++;
                    if (fre[s[i]] > 0) {
                        goal = 1;
                        int len = j - i + 1;
                        if (lmin == -1 || lmin > len) {
                            imin = i;
                            lmin = len;
                        }
                    }
                }
                i++;
            }
        }
        if (lmin == -1) {
            return "";
        }
        return s.substr(imin, lmin);
    }
};
