#include <vector>


using namespace std;


const int C = 26;
int cnt[C];
class Solution {
   public:
    bool isAnagram(string s, string t) {
        int n = s.size();
        int m = t.size();
        if (m != n) return false;
        for (int i = 0; i < C; i++) {
            cnt[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            cnt[s[i] - 'a']++;
            cnt[t[i] - 'a']--;
        }
        for (int i = 0; i < C; i++) {
            if (cnt[i] != 0) return false;
        }
        return true;
    }
};
