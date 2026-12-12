#include <vector>


using namespace std;
#define ll long long

const int D = 9;
int subtreeSize[D + 1];
bool isInit = false;
static void init() {
    if (isInit) return;
    subtreeSize[0] = 0;
    for (int i = 1; i <= D; i++) {
        subtreeSize[i] = subtreeSize[i - 1] * 10 + 1;
    }
    isInit = true;
}
const int N = 1e9;

class Solution {
   public:
    int findKthNumber(int n, int k) {
        init();
        int d = 0;
        int a = n;
        ll b = 1;
        while (a > 0) {
            a /= 10;
            b *= 10;
            d++;
        }
        b /= 10;
        d--;
        int res = 0;
        int i = 1;
        int len = n - b + 1;
        int nxtlen = 0;
        while (k > 0) {
            for (; i < 10; i++) {
                int tree = subtreeSize[d];
                if (len > b) {
                    tree += b;
                    len -= b;
                    nxtlen = b;
                } else {
                    tree += len;
                    nxtlen = len;
                    len = 0;
                }
                if (k <= tree) {
                    break;
                }
                k -= tree;
            }
            res = res * 10 + i;
            k--;
            len = nxtlen;
            i = 0;
            b /= 10;
            d--;
        }
        return res;
    }
};
