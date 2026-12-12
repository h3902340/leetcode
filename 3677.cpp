using namespace std;


const int N = 50;
int d[N];

class Solution {
   public:
    int countBinaryPalindromes(long long n) {
        if (n == 0) {
            return 1;
        }
        if (n == 1) {
            return 2;
        }
        if (n == 2) {
            return 2;
        }
        if (n == 3) {
            return 3;
        }
        int si = 0;
        while (n > 0) {
            d[si++] = n & 1;
            n >>= 1;
        }
        int half = si >> 1;
        int res = (1 << (half + 1)) - 1;
        if ((si & 1) == 0) {
            res -= 1 << (half - 1);
        }
        int i = si - 2;
        int j = 4;
        while (si >= j) {
            if (d[i] == 1) {
                res += 1 << ((si - j + 1) >> 1);
            }
            i--;
            j += 2;
        }
        if (si & 1) {
            if (d[i] == 1) {
                res++;
            }
        }
        bool isPal = true;
        int isSymSmaller = -1;
        i = half;
        j = half;
        if ((si & 1) == 0) {
            j--;
        }
        while (j >= 0) {
            if (d[i] != d[j]) {
                if (isSymSmaller == -1) {
                    if (d[i] < d[j]) {
                        isSymSmaller = 1;
                    } else {
                        isSymSmaller = 0;
                    }
                }
                isPal = false;
                if (!isPal && isSymSmaller != -1) {
                    break;
                }
            }
            i++;
            j--;
        }
        if (isPal) {
            res++;
        } else {
            if (isSymSmaller) {
                res++;
            }
        }
        return res;
    }
};
