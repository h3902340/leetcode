using namespace std;


#define lg2(x) (32 - __builtin_clz(x))
const int N = 1e6;
const int LGN = lg2(N);
const int P = 8;
int C[LGN][LGN];
bool isInit = false;
void init() {
    for (int i = 0; i < LGN; i++) {
        C[i][0] = 1;
        C[i][i] = 1;
        for (int j = 1; j < i; j++) {
            C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
        }
    }
}
int p[P] = {2, 3, 5, 7, 11, 13, 17, 19};
class Solution {
   public:
    int countPrimeSetBits(int left, int right) {
        if (!isInit) {
            init();
            isInit = true;
        }
        return f(right + 1) - f(left);
    }
    int f(int r) {
        int a = lg2(r) - 1;
        int res = 0;
        int s = 0;
        for (int i = a; i >= 0; i--) {
            if (r & (1 << i)) {
                for (int j = 0; j < P; j++) {
                    if (p[j] < s) {
                        continue;
                    }
                    if (p[j] - s > i) {
                        break;
                    }
                    res += C[i][p[j] - s];
                }
                s++;
            }
        }
        return res;
    }
};
