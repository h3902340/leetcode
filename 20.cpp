#include <vector>


using namespace std;


const int N = 1e4;
char st[N];
class Solution {
   public:
    bool isValid(string s) {
        int n = s.size();
        int r = 0;
        st[r] = s[0];
        for (int i = 1; i < n; i++) {
            if (isClosed(s[i])) {
                if (r == -1) {
                    return false;
                }
                if (isSameType(st[r], s[i])) {
                    r--;
                } else {
                    return false;
                }
            } else {
                st[++r] = s[i];
            }
        }
        if (r >= 0) {
            return false;
        }
        return true;
    }
    bool isClosed(char b) { return b == ')' || b == ']' || b == '}'; }
    bool isSameType(char a, char b) {
        return (a == '(' && b == ')') || (a == '[' && b == ']') ||
               (a == '{' && b == '}');
    }
};
