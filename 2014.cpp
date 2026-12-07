#include <vector>


using namespace std;


// n/k <= 7
// 7!+C(7,6)*6!+C(7,5)*5!+...+C(7,1)*1! = 13699
const int STRMAX = 7;
const int C = 26;
const int Q = 13699;
struct Str {
    int c[STRMAX];
    int len;
};
int fre[C];
Str q[Q];
int charArr[STRMAX];

class Solution {
   public:
    string longestSubsequenceRepeatedK(string s, int k) {
        int n = s.size();
        for (int i = 0; i < C; i++) {
            fre[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            fre[s[i] - 'a']++;
        }
        int a = 0;
        int l = 0;
        int r = 0;
        for (int i = C - 1; i >= 0; i--) {
            if (fre[i] >= k) {
                int c = i + 'a';
                q[r].c[0] = c;
                q[r].len = 1;
                r++;
                charArr[a++] = c;
            }
        }
        if (r == 0) {
            return "";
        }
        Str &best = q[l];
        while (l < r) {
            Str &f = q[l++];
            if (best.len < f.len) {
                best = f;
            }
            if (f.len == STRMAX) {
                break;
            }
            Str tmp;
            for (int i = 0; i < f.len; i++) {
                tmp.c[i] = f.c[i];
            }
            tmp.len = f.len + 1;
            for (int i = 0; i < a; i++) {
                tmp.c[f.len] = charArr[i];
                int x = 0;
                int y = 0;
                int cnt = 0;
                while (x < n) {
                    if (s[x] == tmp.c[y]) {
                        y++;
                        if (y == tmp.len) {
                            y = 0;
                            cnt++;
                            if (cnt >= k) {
                                q[r++] = tmp;
                                break;
                            }
                        }
                    }
                    x++;
                }
            }
        }
        string res(best.len, 0);
        for (int i = 0; i < best.len; i++) {
            res[i] = best.c[i];
        }
        return res;
    }
};
