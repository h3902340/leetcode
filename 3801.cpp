using namespace std;


#define ll long long
const int N = 12;
const int LEN = 2000;
const int MASK = 1 << N;
int len[MASK];
int med[MASK];
ll dp[MASK];
int temp[2][LEN];
const int BUCKET_SIZE = 256;
const int MASK2 = BUCKET_SIZE - 1;
const int BIAS = 0x80000000;
int buckets[BUCKET_SIZE];
void radixSort(int n) {
    bool p = false;
    for (int i = 0; i < n; i++) {
        temp[p][i] ^= BIAS;
    }
    for (int j = 0; j < 32; j += 8) {
        for (int i = 0; i < n; i++) {
            buckets[(temp[p][i] >> j) & MASK2]++;
        }
        for (int i = 1; i < BUCKET_SIZE; i++) {
            buckets[i] += buckets[i - 1];
        }
        for (int i = n - 1; i >= 0; i--) {
            temp[!p][--buckets[(temp[p][i] >> j) & MASK2]] = temp[p][i];
        }
        for (int i = 0; i < BUCKET_SIZE; i++) {
            buckets[i] = 0;
        }
        p = !p;
    }
    for (int i = 0; i < n; i++) {
        temp[p][i] ^= BIAS;
    }
}

class Solution {
   public:
    long long minMergeCost(vector<vector<int>>& lists) {
        int n = lists.size();
        int cap = 1 << n;
        for (int m = 1; m < cap; m++) {
            if (__builtin_popcount(m) == 1) {
                int i = __builtin_ctz(m);
                int k = lists[i].size();
                len[m] = k;
                med[m] = lists[i][(k - 1) >> 1];
                dp[m] = 0;
                continue;
            }
            int k = 0;
            ll r = 0;
            for (int i = 0; i < n; i++) {
                if (m & (1 << i)) {
                    int l = lists[i].size();
                    for (int j = 0; j < l; j++) {
                        temp[0][k++] = lists[i][j];
                    }
                }
            }
            for (int a = 1; a < m; a++) {
                if ((a | m) != m) {
                    continue;
                }
                int b = m ^ a;
                ll t = dp[a] + dp[b] + len[a] + len[b] + abs(med[a] - med[b]);
                if (r == 0 || r > t) {
                    r = t;
                }
            }
            radixSort(k);
            len[m] = k;
            med[m] = temp[0][(k - 1) >> 1];
            dp[m] = r;
        }
        return dp[cap - 1];
    }
};
