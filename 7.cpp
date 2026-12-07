#include <vector>


using namespace std;


const int maxQ = INT32_MAX / 10;
const int maxR = INT32_MAX % 10;
const int minQ = INT32_MIN / 10;
const int minR = INT32_MIN % 10;
const int D = 10;
int digits[D];

class Solution {
   public:
    int reverse(int x) {
        bool isNeg = x < 0;
        int d = 0;
        while (x != 0) {
            int r = x % 10;
            if (r < 0) {
                r = -r;
            }
            digits[d++] = r;
            x /= 10;
        }
        int res = 0;
        if (isNeg) {
            for (int i = 0; i < d; i++) {
                if (minQ > res) {
                    return 0;
                } else if (minQ == res && minR > -digits[i]) {
                    return 0;
                }
                res = res * 10 - digits[i];
            }
        } else {
            for (int i = 0; i < d; i++) {
                if (maxQ < res) {
                    return 0;
                } else if (maxQ == res && maxR < digits[i]) {
                    return 0;
                }
                res = res * 10 + digits[i];
            }
        }
        return res;
    }
};
