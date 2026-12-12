using namespace std;


const int C = 26;
int cnt[C];
class Solution {
   public:
    int longestBalanced(string s) {
        int n = s.size();
        int res = 0;
        for (int i = 0; i < n; i += 2) {
            for (int j = i; j < n; j++) {
                cnt[s[j] - 'a']++;
                bool ok = true;
                int c = cnt[s[j] - 'a'];
                for (int k = 0; k < C; k++) {
                    if (cnt[k] > 0 && cnt[k] != c) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    int a = j - i + 1;
                    if (res < a) {
                        res = a;
                    }
                }
            }
            cnt[s[i] - 'a']--;
            for (int j = n - 1; j > i; j--) {
                bool ok = true;
                int c = cnt[s[j] - 'a'];
                for (int k = 0; k < C; k++) {
                    if (cnt[k] > 0 && cnt[k] != c) {
                        ok = false;
                        break;
                    }
                }
                if (ok) {
                    int a = j - i;
                    if (res < a) {
                        res = a;
                    }
                }
                cnt[s[j] - 'a']--;
            }
        }
        return res;
    }
};
