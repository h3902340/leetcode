#include <vector>


using namespace std;


class Solution {
   public:
    string reverseParentheses(string s) {
        int n = s.size();
        string res(n, 0);
        int j = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == ')') {
                j--;
                string temp = "";
                while (res[j] != '(') {
                    temp += res[j];
                    j--;
                }
                for (auto e : temp) {
                    res[j++] = e;
                }
            } else {
                res[j++] = s[i];
            }
        }
        return res.substr(0, j);
    }
};
