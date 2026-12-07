using namespace std;


class Solution {
   public:
    int countBinarySubstrings(string s) {
        int n = s.size();
        int a = 0;
        int b = 1;
        int res = 0;
        for (int i = 1; i < n; i++) {
            if (s[i - 1] == s[i]) {
                b++;
            } else {
                a = b;
                b = 1;
            }
            if (a >= b) {
                res++;
            }
        }
        return res;
    }
};
