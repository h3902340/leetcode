using namespace std;


#define ll long long
class Solution {
   public:
    long long maximumSubsequenceCount(string text, string pattern) {
        int n = text.size();
        if (pattern[0] == pattern[1]) {
            int a = 0;
            for (int i = 0; i < n; i++) {
                if (text[i] == pattern[0]) {
                    a++;
                }
            }
            return (ll)a * (a + 1) >> 1;
        }
        ll res = 0;
        int a = 0;
        int b = 0;
        for (int i = 0; i < n; i++) {
            if (text[i] == pattern[0]) {
                a++;
            } else if (text[i] == pattern[1]) {
                res += a;
                b++;
            }
        }
        res += max(a, b);
        return res;
    }
};
