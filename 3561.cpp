#include <vector>


using namespace std;


const int NMAX = 1e5;
char st[NMAX];

class Solution {
   public:
    string resultingString(string s) {
        int n = s.size();
        st[0] = s[0];
        int t = 0;
        for (int i = 1; i < n; i++) {
            if (t == -1) {
                st[++t] = s[i];
                continue;
            }
            if (abs(st[t] - s[i]) == 1 || abs(st[t] - s[i]) == 25) {
                t--;
            } else {
                st[++t] = s[i];
            }
        }
        string res = "";
        for (int i = 0; i <= t; i++) {
            res += st[i];
        }
        return res;
    }
};
