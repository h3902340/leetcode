using namespace std;


#define ll long long
struct Data {
    int y;
    int v;
};
const int N = 5e4;
const int LEN = N << 1;
Data arr[2][LEN];
const int BIT = 8;
const int TOTAL_BIT = 32;
const int BUCKET_SIZE = 1 << BIT;
const int MASK2 = BUCKET_SIZE - 1;
const int BIAS = 0x80000000;
int buckets[BUCKET_SIZE];
void radixSort(int n) {
    bool p = 0;
    bool q = 1;
    for (int i = 0; i < n; i++) {
        arr[p][i].y ^= BIAS;
    }
    for (int j = 0; j < TOTAL_BIT; j += BIT) {
        for (int i = 0; i < n; i++) {
            buckets[(arr[p][i].y >> j) & MASK2]++;
        }
        for (int i = 1; i < BUCKET_SIZE; i++) {
            buckets[i] += buckets[i - 1];
        }
        for (int i = n - 1; i >= 0; i--) {
            arr[q][--buckets[(arr[p][i].y >> j) & MASK2]] = arr[p][i];
        }
        for (int i = 0; i < BUCKET_SIZE; i++) {
            buckets[i] = 0;
        }
        swap(p, q);
    }
    for (int i = 0; i < n; i++) {
        arr[p][i].y ^= BIAS;
    }
}

class Solution {
   public:
    double separateSquares(vector<vector<int>>& squares) {
        int n = squares.size();
        int j = 0;
        ll total = 0;
        for (int i = 0; i < n; i++) {
            int y = squares[i][1];
            int v = squares[i][2];
            arr[0][j++] = {y, v};
            arr[0][j++] = {y + v, -v};
            total += (ll)v * v;
        }
        radixSort(j);
        ll v = arr[0][0].v;
        int y = arr[0][0].y;
        ll a = 0;
        for (int i = 1; i < j; i++) {
            ll d = v * (arr[0][i].y - y);
            if (((a + d) << 1) >= total) {
                return y + ((double)total / 2 - a) / v;
            }
            a += d;
            v += arr[0][i].v;
            y = arr[0][i].y;
        }
        return 0;
    }
};
