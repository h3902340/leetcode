#include <vector>


using namespace std;


const int CMAX = 26;
const int N = 1e5;
int lastIndex[CMAX];
int st[N];

class Solution {
   public:
    string robotWithString(string s) {
        int n = s.size();
        for (int i = 0; i < CMAX; i++) {
            lastIndex[i] = -1;
        }
        string t(n, 0);
        int k = 0;
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a';
            lastIndex[c] = i;
        }
        int c = 0;
        for (; c < CMAX; c++) {
            if (lastIndex[c] != -1) {
                break;
            }
        }
        int r = -1;
        int i = 0;
        for (; i <= lastIndex[c]; i++) {
            int d = s[i] - 'a';
            if (d == c) {
                t[k++] = s[i];
            } else {
                st[++r] = d;
            }
        }
        c++;
        for (; c < CMAX; c++) {
            while (r >= 0 && st[r] <= c) {
                t[k++] = st[r--] + 'a';
            }
            for (; i <= lastIndex[c]; i++) {
                int d = s[i] - 'a';
                if (d == c) {
                    t[k++] = s[i];
                } else {
                    st[++r] = d;
                }
            }
        }
        return t;
    }
};
