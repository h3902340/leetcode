#include <vector>


using namespace std;


#define ll long long
const int K = 9;
const int N = 30;
ll dp[K + 1][N];
int cnt[K + 1];
bool allFull() {
    for (int i = 2; i <= K; i++) {
        if (cnt[i] < N) {
            return false;
        }
    }
    return true;
}
const int D = 31;
int digits[D];
int tmp[D];
ll digitsToInt(int d) {
    ll n = 0;
    for (int i = 0; i < d; i++) {
        n = n * 10 + digits[i];
    }
    return n;
}
bool isKMirror(int d, int k) {
    ll n = digitsToInt(d);
    d = 0;
    while (n > 0) {
        tmp[d++] = n % k;
        n /= k;
    }
    int i = 0;
    int j = d - 1;
    while (i <= j) {
        if (tmp[i] != tmp[j]) {
            return false;
        }
        i++;
        j--;
    }
    return true;
}

bool isInit = false;
static void init() {
    if (isInit) return;
    for (int i = 2; i <= K; i++) {
        cnt[i] = 0;
    }
    ll i = 1;
    int a = 1;
    ll j = 1;
    bool isAllfull = false;
    while (!isAllfull) {
        ll cap = i * 10;
        while (i < cap) {
            ll n = i;
            int x = a - 1;
            int y = a;
            digits[x] = n % 10;
            n /= 10;
            while (n > 0) {
                int r = n % 10;
                digits[--x] = r;
                digits[y++] = r;
                n /= 10;
            }
            n = digitsToInt(y);
            for (int k = 2; k <= K; k++) {
                if (cnt[k] == N) continue;
                if (isKMirror(y, k)) {
                    dp[k][cnt[k]++] = n;
                }
            }
            isAllfull = allFull();
            if (isAllfull) break;
            i++;
        }
        cap = j * 10;
        while (j < cap) {
            ll n = j;
            int x = a;
            int y = a;
            while (n > 0) {
                int r = n % 10;
                digits[--x] = r;
                digits[y++] = r;
                n /= 10;
            }
            n = digitsToInt(y);
            for (int k = 2; k <= K; k++) {
                if (cnt[k] == N) continue;
                if (isKMirror(y, k)) {
                    dp[k][cnt[k]++] = n;
                }
            }
            isAllfull = allFull();
            if (isAllfull) break;
            j++;
        }
        a++;
    }
    for (int k = 2; k <= K; k++) {
        for (int i = 1; i < N; i++) {
            dp[k][i] += dp[k][i - 1];
        }
    }
    isInit = true;
}

class Solution {
   public:
    long long kMirror(int k, int n) {
        init();
        return dp[k][n - 1];
    }
};
