using namespace std;


const int C = 26;
const char a = 'a';
int rem[C];
int cnt[C];

class Solution {
   public:
    string lexSmallestAfterDeletion(string& s) {
        int n = s.size();
        for (int i = 0; i < C; i++) {
            rem[i] = 0;
            cnt[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            rem[s[i] - a]++;
        }
        int j = 0;
        for (int i = 0; i < n; i++) {
            if (j > 0) {
                while (j > 0 && s[j - 1] > s[i]) {
                    int t = s[j - 1] - a;
                    if (rem[t] > 0) {
                        j--;
                        cnt[t]--;
                    } else if (cnt[t] > 1) {
                        j--;
                        cnt[t]--;
                    } else {
                        break;
                    }
                }
            }
            s[j++] = s[i];
            int x = s[i] - a;
            rem[x]--;
            cnt[x]++;
        }
        int last = s[j - 1] - a;
        while (cnt[last] > 1) {
            cnt[last]--;
            j--;
            last = s[j - 1] - a;
        }
        s.resize(j);
        return s;
    }
};
