#include <vector>


using namespace std;


const int N = 50;
int st[N];
class Solution {
   public:
    int scoreOfParentheses(string s) {
        int n = s.size();
        int r = -1;
        for (int i = 0; i < n; i++) {
            if (s[i] == ')') {
                if (st[r] == 0) {
                    st[r] = 1;
                } else {
                    int temp = 0;
                    while (st[r] != 0) {
                        temp += st[r];
                        r--;
                    }
                    st[r] = temp << 1;
                }
            } else {
                st[++r] = 0;
            }
        }
        int res = 0;
        for (int i = 0; i <= r; i++) {
            res += st[i];
        }
        return res;
    }
};
