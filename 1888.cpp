using namespace std;


class Solution {
   public:
    int minFlips(string s) {
        int n = s.size();
        int suf = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                if (i & 1) {
                    suf++;
                } else {
                    suf--;
                }
            }
        }
        int h2 = n >> 1;
        int h1 = n - h2;
        int res = min(h1 + suf, h2 - suf);
        if ((n & 1) == 0) {
            return res;
        }
        for (int i = 0; i < n - 1; i++) {
            if (s[i] == '0') {
                suf += 2;
            }
            suf = -suf;
            int a = min(h1 + suf, h2 - suf);
            res = min(res, a);
        }
        return res;
    }
};
