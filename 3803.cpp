using namespace std;


const int MOD = 3;
const char a = 'a';
class Solution {
   public:
    int residuePrefixes(string s) {
        int n = s.size();
        int m = 0;
        int res = 0;
        int len = 0;
        for (int i = 0; i < n; i++) {
            m |= (1 << (s[i] - a));
            len++;
            if (len == MOD) {
                len = 0;
            }
            int c = __builtin_popcount(m);
            if (c >= MOD) {
                break;
            }
            if (len == c) {
                res++;
            }
        }
        return res;
    }
};
