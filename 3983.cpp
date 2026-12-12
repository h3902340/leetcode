#include <string>
#include <vector>
using namespace std;

class Solution {
   public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size();
        int m = t.size();
        if (n > m) {
            return false;
        }
        int a = 0;
        int b = 0;
        for (int j = 0; j < m; j++) {
            bool flag = false;
            if (s[a] == t[j]) {
                a++;
                flag = true;
            }
            if (s[b] == t[j]) {
                b++;
            } else if (!flag) {
                b = max(b, a + 1);
            }
            if (b == n) {
                return true;
            }
        }
        return false;
    }
};
