#include <vector>


using namespace std;


class Solution {
   public:
    string strWithout3a3b(int a, int b) {
        int i = 0;
        if (a < b) {
            return f(a, b, 'a', 'b');
        }
        return f(b, a, 'b', 'a');
    }
    string f(int a, int b, char x, char y) {
        int n = a + b;
        string res(n, 0);
        int q = b / (a + 1);
        int r = b % (a + 1);
        int i = 0;
        bool isX = false;
        while (i < n) {
            if (isX) {
                res[i++] = x;
            } else {
                if (r > 0) {
                    for (int j = 0; j <= q; j++) {
                        res[i++] = y;
                    }
                    r--;
                } else {
                    for (int j = 0; j < q; j++) {
                        res[i++] = y;
                    }
                }
            }
            isX = !isX;
        }
        return res;
    }
};
