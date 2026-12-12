using namespace std;


struct Data {
    int c;
    int v;
};
const int N = 1e5;
const int BIT = 8;
const int TOTAL_BIT = 32;
const int BUCKET_SIZE = 1 << BIT;
const int MASK = BUCKET_SIZE - 1;
int buckets[BUCKET_SIZE];
Data arr[2][N];
void radixSort(int n) {
    bool p = 0;
    bool q = 1;
    for (int j = 0; j < TOTAL_BIT; j += BIT) {
        for (int i = 0; i < n; i++) {
            buckets[(arr[p][i].c >> j) & MASK]++;
        }
        for (int i = 1; i < BUCKET_SIZE; i++) {
            buckets[i] += buckets[i - 1];
        }
        for (int i = n - 1; i >= 0; i--) {
            arr[q][--buckets[(arr[p][i].c >> j) & MASK]] = arr[p][i];
        }
        fill(begin(buckets), end(buckets), 0);
        swap(p, q);
    }
}
int prefixMx[N];

class Solution {
   public:
    int maxCapacity(vector<int>& costs, vector<int>& capacity, int budget) {
        int n = costs.size();
        for (int i = 0; i < n; i++) {
            arr[0][i] = {costs[i], capacity[i]};
        }
        radixSort(n);
        prefixMx[0] = arr[0][0].v;
        int j = n - 1;
        int res = arr[0][0].c < budget ? arr[0][0].v : 0;
        for (int i = 1; i < n; i++) {
            prefixMx[i] = max(prefixMx[i - 1], arr[0][i].v);
            int b = budget - arr[0][i].c;
            if (b <= 0) {
                break;
            }
            while (j >= 0 && arr[0][j].c >= b) {
                j--;
            }
            if (j == -1) {
                res = max(res, arr[0][i].v);
            } else {
                int k = min(i - 1, j);
                res = max(res, arr[0][i].v + prefixMx[k]);
            }
        }
        return res;
    }
};
