using namespace std;


const int D = 31;
const int SYMBOL = 10;
int cnt[D][SYMBOL];
bool isInit = false;
static void init() {
    for (int i = 0; i < D; i++) {
        for (int j = 0; j < SYMBOL; j++) {
            cnt[i][j] = 0;
        }
        int a = 1 << i;
        while (a > 0) {
            int r = a % SYMBOL;
            cnt[i][r]++;
            a /= SYMBOL;
        }
    }
    isInit = true;
}
int temp[SYMBOL];

class Solution {
   public:
    bool reorderedPowerOf2(int n) {
        if (!isInit) {
            init();
        }
        for (int j = 0; j < SYMBOL; j++) {
            temp[j] = 0;
        }
        while (n > 0) {
            int r = n % SYMBOL;
            temp[r]++;
            n /= SYMBOL;
        }
        for (int i = 0; i < D; i++) {
            bool isEqual = true;
            for (int j = 0; j < SYMBOL; j++) {
                if (cnt[i][j] != temp[j]) {
                    isEqual = false;
                    break;
                }
            }
            if (isEqual) {
                return true;
            }
        }
        return false;
    }
};
