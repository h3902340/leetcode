#include <vector>


using namespace std;


const int D = 9;
int digits[D];
class Solution {
   public:
    int maxDiff(int num) {
        int a = num;
        int d = 0;
        while (a > 0) {
            digits[d++] = a % 10;
            a /= 10;
        }
        int res = 0;
        for (int i = d - 1; i >= 0; i--) {
            if (digits[i] != 9) {
                int t = (9 - digits[i]) * fastPow(10, i);
                for (int j = i; j >= 0; j--) {
                    if (digits[j] == digits[i]) {
                        res += t;
                    }
                    t /= 10;
                }
                break;
            }
        }
        for (int i = d - 1; i >= 0; i--) {
            if (digits[i] != 1 && digits[i] != 0) {
                int t = fastPow(10, i);
                if (i == d - 1) {
                    t *= (digits[i] - 1);
                } else {
                    t *= digits[i];
                }
                for (int j = i; j >= 0; j--) {
                    if (digits[j] == digits[i]) {
                        res += t;
                    }
                    t /= 10;
                }
                break;
            }
        }
        return res;
    }
    int fastPow(int a, int b) { return fastPowInternal(a, b, 1); }
    int fastPowInternal(int a, int b, int v) {
        if (b == 0) return v;
        if (b & 1) {
            return fastPowInternal(a, b - 1, v * a);
        }
        return fastPowInternal(a * a, b >> 1, v);
    }
};
