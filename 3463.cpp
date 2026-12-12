using namespace std;


const char ZERO = '0';
int mul(int a, int b, int p) { return a * b % p; }
int pow(int a, int b, int p) {
    if (a == 0) return 0;
    if (a == 1) return 1;
    if (b == 0) return 1;
    if (b & 1) {
        int temp = pow(a, b - 1, p);
        return mul(a, temp, p);
    }
    int temp = pow(a, b >> 1, p);
    return mul(temp, temp, p);
}
int inv(int a, int p) { return pow(a, p - 2, p); }

class Solution {
   public:
    bool hasSameDigits(string s) {
        int n = s.size();
        return triSum(s, 0, n - 1) == triSum(s, 1, n - 1);
    }
    int triSum(string& s, int start, int len) {
        int a = 0;  // 2^a
        int b = 0;  // (5^b)c
        int c = 1;
        int d = 1;
        int res = s[start] - ZERO + s[start + len - 1] - ZERO;
        for (int i = start + 1; i < start + len - 1; i++) {
            int e = start + len - i;
            while (e % 5 == 0) {
                e /= 5;
                b++;
            }
            c = c * e % 5;
            while (e % 2 == 0) {
                e >>= 1;
                a++;
            }
            e = i - start;
            while (e % 5 == 0) {
                e /= 5;
                b--;
            }
            c = c * inv(e, 5) % 5;
            while (e % 2 == 0) {
                e >>= 1;
                a--;
            }
            if (b == 0) {
                if ((a == 0 && (c % 2 == 1)) || (a > 0 && (c % 2 == 0))) {
                    d = c;
                } else {
                    d = c + 5;
                }
            } else {
                if (a == 0) {
                    d = 5;
                } else {
                    d = 0;
                }
            }
            res += (s[i] - ZERO) * d;
        }
        return res % 10;
    }
};
