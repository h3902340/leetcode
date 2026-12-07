using namespace std;


const int N = 250;
const int SQRTN = 16;
int arr[N + 1];
bool isInit = false;
int gcd(int a, int b) {
    int atz = __builtin_ctz(a);
    int btz = __builtin_ctz(b);
    int d = min(atz, btz);
    a >>= atz;
    b >>= btz;
    while (a != b) {
        if (a < b) {
            swap(a, b);
        }
        a -= b;
        a >>= __builtin_ctz(a);
    }
    return a <<= d;
}
void init() {
    for (int i = 0; i <= N; i++) {
        arr[i] = 0;
    }
    for (int i = 2; i < SQRTN; i += 2) {
        int a = i * i;
        for (int j = 1; j < SQRTN; j += 2) {
            int b = a + j * j;
            if (b > N) {
                break;
            }
            int g = gcd(i, j);
            if (g != 1) {
                continue;
            }
            for (int k = b; k <= N; k += b) {
                arr[k] += 2;
            }
        }
    }
    for (int i = 1; i <= N; i++) {
        arr[i] += arr[i - 1];
    }
}
class Solution {
   public:
    int countTriples(int n) {
        if (!isInit) {
            init();
            isInit = true;
        }
        return arr[n];
    }
};
