using namespace std;


class Solution {
   public:
    string maximumXor(string s, string t) {
        int n = s.size();
        string res(n, 0);
        int cnt = 0;
        for (int i = 0; i < n; i++) {
            if (t[i] == '1') {
                cnt++;
            }
        }
        int cnt2 = 0;
        for (int i = 0; i < n; i++) {
            res[i] = s[i];
            if (s[i] == '0') {
                cnt2++;
            }
        }
        for (int i = 0; i < n; i++) {
            if (cnt == 0) {
                break;
            }
            if (s[i] == '0') {
                res[i] = '1';
                cnt--;
            }
        }
        for (int i = n - 1; i >= 0; i--) {
            if (cnt == 0) {
                break;
            }
            if (s[i] == '1') {
                res[i] = '0';
                cnt--;
            }
        }
        return res;
    }
};
