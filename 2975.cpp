#include <vector>
using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
const int N = 602;
const int BIT = 8;
const int TOTAL_BIT = 32;
const int BUCKET_SIZE = 1 << BIT;
const int MASK = BUCKET_SIZE - 1;
int buckets[BUCKET_SIZE];
vector<int> temp(N);
void radixSort(vector<int>& nums, int n) {
    for (int j = 0; j < TOTAL_BIT; j += BIT) {
        for (int i = 0; i < n; i++) {
            buckets[(nums[i] >> j) & MASK]++;
        }
        for (int i = 1; i < BUCKET_SIZE; i++) {
            buckets[i] += buckets[i - 1];
        }
        for (int i = n - 1; i >= 0; i--) {
            temp[--buckets[(nums[i] >> j) & MASK]] = nums[i];
        }
        fill(begin(buckets), end(buckets), 0);
        swap(nums, temp);
    }
}
const int TABLE_SIZE = N * N;
int se[TABLE_SIZE];
void init() {
    for (int i = 0; i < TABLE_SIZE; i++) {
        se[i] = 0;
    }
}
void insert(int a) {
    int k = a % TABLE_SIZE;
    while (se[k]) {
        if (se[k] == a) {
            return;
        }
        k++;
        if (k == TABLE_SIZE) {
            k = 0;
        }
    }
    se[k] = a;
}
bool search(int a) {
    int k = a % TABLE_SIZE;
    while (se[k] && se[k] != a) {
        k++;
        if (k == TABLE_SIZE) {
            k = 0;
        }
    }
    return se[k] == a;
}

class Solution {
   public:
    int maximizeSquareArea(int m, int n, vector<int>& hFences,
                           vector<int>& vFences) {
        hFences.push_back(1);
        hFences.push_back(m);
        vFences.push_back(1);
        vFences.push_back(n);
        int x = hFences.size();
        int y = vFences.size();
        radixSort(hFences, x);
        radixSort(vFences, y);
        init();
        for (int i = 0; i < x; i++) {
            for (int j = i + 1; j < x; j++) {
                insert(hFences[j] - hFences[i]);
            }
        }
        int res = 0;
        for (int l = y - 1; l >= 1; l--) {
            bool allSmaller = true;
            for (int i = 0; i + l < y; i++) {
                int d = vFences[i + l] - vFences[i];
                if (res < d) {
                    allSmaller = false;
                    if (search(d)) {
                        res = d;
                    }
                }
            }
            if (allSmaller) {
                break;
            }
        }
        if (res == 0) {
            return -1;
        }
        return (ll)res * res % MOD;
    }
};
