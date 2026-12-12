using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
const int BUCKET_SIZE = 256;
const int MASK = 255;
const int BIAS = 0x80000000;
const int N = 1e5;
int temp[2][N];
int buckets[BUCKET_SIZE];
void radixSort(int n) {
    bool p = false;
    for (int i = 0; i < n; i++) {
        temp[p][i] ^= BIAS;
    }
    for (int j = 0; j < 32; j += 8) {
        for (int i = 0; i < n; i++) {
            buckets[(temp[p][i] >> j) & MASK]++;
        }
        for (int i = 1; i < BUCKET_SIZE; i++) {
            buckets[i] += buckets[i - 1];
        }
        for (int i = n - 1; i >= 0; i--) {
            temp[!p][--buckets[(temp[p][i] >> j) & MASK]] = temp[p][i];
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
    int countTrapezoids(vector<vector<int>>& points) {
        int n = points.size();
        for (int i = 0; i < n; i++) {
            temp[0][i] = points[i][1];
        }
        radixSort(n);
        ll res = 0;
        ll acc = 0;
        int i = 0;
        while (i < n) {
            int b = temp[0][i];
            ll c = 1;
            i++;
            while (i < n) {
                if (temp[0][i] == b) {
                    c++;
                    i++;
                } else {
                    break;
                }
            }
            ll a = c * (c - 1) >> 1;
            res += acc * a;
            acc += a;
        }
        return res % MOD;
    }
};
