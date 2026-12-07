using namespace std;


class Solution {
   public:
    string makeFancyString(string s) {
        char cur = 0;
        int cnt = 0;
        int i = 0;
        for (auto &c : s) {
            if (cur == c && cnt == 2) {
                continue;
            }
            if (cur != c) {
                cur = c;
                cnt = 0;
            }
            s[i++] = c;
            cnt++;
        }
        s.resize(i);
        return s;
    }
};
