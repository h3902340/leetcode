using namespace std;


const int U = 128;
int cnt[U];
class Solution {
   public:
    int mirrorFrequency(string s) {
        int n = s.size();
        for (int i = 0; i < n; i++) {
            cnt[s[i]]++;
        }
        int res = 0;
        for (int i = 'a'; i <= 'm'; i++) {
            res += abs(cnt[i] - cnt['z' - i + 'a']);
            cnt[i] = 0;
            cnt['z' - i + 'a'] = 0;
        }
        for (int i = '0'; i <= '4'; i++) {
            res += abs(cnt[i] - cnt['9' - i + '0']);
            cnt[i] = 0;
            cnt['9' - i + '0'] = 0;
        }
        return res;
    }
};
