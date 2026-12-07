using namespace std;


const int BIT = 8;
const int TOTAL = 32;
const int BUCKET_SIZE = 1 << BIT;
const int MASK2 = BUCKET_SIZE - 1;
const int BIAS = 0x80000000;
int buckets[BUCKET_SIZE];
void radixSort(vector<int>& arr, int n) {
    vector<int> temp(n);
    for (int i = 0; i < n; i++) {
        arr[i] ^= BIAS;
    }
    for (int j = 0; j < TOTAL; j += BIT) {
        for (int i = 0; i < n; i++) {
            buckets[(arr[i] >> j) & MASK2]++;
        }
        for (int i = 1; i < BUCKET_SIZE; i++) {
            buckets[i] += buckets[i - 1];
        }
        for (int i = n - 1; i >= 0; i--) {
            temp[--buckets[(arr[i] >> j) & MASK2]] = arr[i];
        }
        for (int i = 0; i < BUCKET_SIZE; i++) {
            buckets[i] = 0;
        }
        swap(arr, temp);
    }
    for (int i = 0; i < n; i++) {
        arr[i] ^= BIAS;
    }
}

class Solution {
   public:
    vector<vector<int>> minimumAbsDifference(vector<int>& arr) {
        int n = arr.size();
        radixSort(arr, n);
        int mn = INT32_MAX;
        vector<vector<int>> res(n);
        int j = 0;
        for (int i = 1; i < n; i++) {
            int d = arr[i] - arr[i - 1];
            if (mn > d) {
                j = 0;
                res[j++] = {arr[i - 1], arr[i]};
                mn = d;
            } else if (mn == d) {
                res[j++] = {arr[i - 1], arr[i]};
            }
        }
        res.resize(j);
        return res;
    }
};
