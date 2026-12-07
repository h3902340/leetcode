using namespace std;


int f1[26];
int f2[26];
class Solution {
   public:
    bool checkStrings(string s1, string s2) {
        int n = s1.size();
        memset(f1, 0, sizeof(f1));
        memset(f2, 0, sizeof(f2));
        for (int i = 0; i < n; i += 2) {
            f1[s1[i] - 'a']++;
            f2[s2[i] - 'a']++;
        }
        for (int i = 0; i < 26; i++) {
            if (f1[i] != f2[i]) {
                return false;
            }
        }
        memset(f1, 0, sizeof(f1));
        memset(f2, 0, sizeof(f2));
        for (int i = 1; i < n; i += 2) {
            f1[s1[i] - 'a']++;
            f2[s2[i] - 'a']++;
        }
        for (int i = 0; i < 26; i++) {
            if (f1[i] != f2[i]) {
                return false;
            }
        }
        return true;
    }
};
