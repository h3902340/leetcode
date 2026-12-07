using namespace std;


class Solution {
   public:
    string makeLargestSpecial(string s) {
        int n = s.size();
        int d = 0;
        int j = -1;
        vector<string> tmp;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                d--;
            } else {
                d++;
            }
            if (d == 0) {
                string a = makeLargestSpecial(s.substr(j + 2, i - j - 2));
                tmp.push_back('1' + a + '0');
                j = i;
            }
        }
        sort(begin(tmp), end(tmp));
        string res;
        for (int i = tmp.size() - 1; i >= 0; i--) {
            res += tmp[i];
        }
        return res;
    }
};
