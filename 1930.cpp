using namespace std;


const int U = 26;
const char a = 'a';
int two[U];
int three[U];

class Solution {
   public:
    int countPalindromicSubsequence(string s) {
        int n = s.size();
        int one = 0;
        for (int i = 0; i < U; i++) {
            two[i] = 0;
            three[i] = 0;
        }
        one |= (1 << (s[0] - a));
        one |= (1 << (s[1] - a));
        two[s[0] - a] |= (1 << (s[1] - a));
        for (int i = 2; i < n; i++) {
            int c = s[i] - a;
            three[c] = two[c];
            for (int j = 0; j < U; j++) {
                if (one & (1 << j)) {
                    two[j] |= (1 << c);
                }
            }
            one |= (1 << c);
        }
        int res = 0;
        for (int i = 0; i < U; i++) {
            res += __builtin_popcount(three[i]);
        }
        return res;
    }
};
