using namespace std;


const int C = 26;
int mp[C];
class Solution {
   public:
    string mergeCharacters(string s, int k) {
        int n = s.size();
        int j = 1;
        int l = 0;
        for (int i = 0; i < C; i++) {
            mp[i] = -1;
        }
        mp[s[0] - 'a'] = 0;
        for (int i = 1; i < n; i++) {
            int c = s[i] - 'a';
            if (mp[c] != -1 && mp[c] + k >= i - l) {
                l++;
                continue;
            }
            s[j++] = s[i];
            mp[c] = i - l;
        }
        s.resize(j);
        return s;
    }
};
