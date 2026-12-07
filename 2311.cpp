#include <vector>


using namespace std;


class Solution {
   public:
    int longestSubsequence(string s, int k) {
        int n = s.size();
        int a = 0;
        int res = 0;
        for (int i = n - 1; i >= 0; i--) {
            if (s[i] == '0') {
                res++;
            } else {
                if (a > k) continue;
                int shift = n - 1 - i;
                if (shift > 30) {
                    continue;
                }
                a += (1 << shift);
                if (a <= k) {
                    res++;
                }
            }
        }
        return res;
    }
};
