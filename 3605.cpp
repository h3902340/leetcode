using namespace std;


#define lg2(n) (31 - __builtin_clz(n))
const int N = 1e5;
const int LGN = lg2(N) + 1;
int rmq[N][LGN];
int len[N];
int gcd(int a, int b) {
    if (a == 0) {
        return b;
    }
    if (b == 0) {
        return a;
    }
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
void init(vector<int>& arr, int n) {
    int lgn = lg2(n);
    for (int i = 0; i < n; i++) {
        rmq[i][0] = arr[i];
    }
    int k = 1;
    for (int l = 1; l <= lgn; l++) {
        int cap = n - (k << 1) + 1;
        for (int i = 0; i < cap; i++) {
            rmq[i][l] = gcd(rmq[i][l - 1], rmq[i + k][l - 1]);
        }
        k <<= 1;
    }
}
int findGCD(int i, int j) {
    int k = lg2(j - i + 1);
    return gcd(rmq[i][k], rmq[j - (1 << k) + 1][k]);
}

class Solution {
   public:
    int minStable(vector<int>& nums, int maxC) {
        int n = nums.size();
        init(nums, n);
        int a = 0;
        int i = 0;
        for (int j = 0; j < n; j++) {
            a = gcd(a, nums[j]);
            while (a == 1) {
                len[i] = j - i;
                i++;
                if (i > j) {
                    a = 0;
                    break;
                }
                a = findGCD(i, j);
            }
        }
        for (int j = i; j < n; j++) {
            len[j] = n - j;
        }
        int l = 0;
        int r = n;
        int res = n;
        while (l <= r) {
            int mid = (l + r) >> 1;
            int k = maxC;
            bool ok = true;
            for (int i = 0; i < n - mid; i++) {
                if (len[i] <= mid) {
                    continue;
                }
                if (k == 0) {
                    ok = false;
                    break;
                }
                i += mid;
                k--;
            }
            if (ok) {
                r = mid - 1;
                res = mid;
            } else {
                l = mid + 1;
            }
        }
        return res;
    }
};
