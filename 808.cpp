using namespace std;


const int TOL = 1e7;
const int HALF = TOL >> 1;
const int CAP = 179;
int memo[CAP][CAP];
bool isInit = false;
static void init() {
    for (int i = 1; i < CAP; i++) {
        for (int j = 1; j < CAP; j++) {
            memo[i][j] = -1;
        }
    }
    isInit = true;
}
class Solution {
   public:
    double soupServings(int n) {
        if (!isInit) {
            init();
        }
        int a = (n + 24) / 25;
        if (a >= CAP) {
            return 1;
        }
        return (double)f(a, a) / TOL;
    }
    int f(int a, int b) {
        if (a <= 0 && b <= 0) {
            return HALF;
        }
        if (a <= 0) {
            return TOL;
        }
        if (b <= 0) {
            return 0;
        }
        if (memo[a][b] != -1) {
            return memo[a][b];
        }
        int res = (f(a - 4, b) + f(a - 3, b - 1) + f(a - 2, b - 2) +
                   f(a - 1, b - 3)) >>
                  2;
        memo[a][b] = res;
        return res;
    }
};
