using namespace std;


const int D = 10;
bool isInit = false;
int fact[D];
void init() {
    fact[0] = 1;
    for (int i = 1; i < D; i++) {
        fact[i] = fact[i - 1] * i;
    }
}
int cnt[D];

class Solution {
   public:
    bool isDigitorialPermutation(int n) {
        if (!isInit) {
            init();
            isInit = true;
        }
        for (int i = 0; i < D; i++) {
            cnt[i] = 0;
        }
        int s = 0;
        int l = 0;
        while (n > 0) {
            int d = n % 10;
            cnt[d]++;
            s += fact[d];
            n /= 10;
            l++;
        }
        while (s > 0) {
            int d = s % 10;
            if (cnt[d] == 0) {
                return false;
            }
            cnt[d]--;
            s /= 10;
            l--;
        }
        return l == 0;
    }
};
