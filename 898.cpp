using namespace std;


const int N = 5e4;
const int LEN = N << 5;
const int BUCKET_SIZE = 256;
const int MASK = 255;
int buckets[BUCKET_SIZE];
vector<int> temp(LEN);
vector<int> all(LEN);
void radixSort(vector<int>& nums, int n) {
    for (int j = 0; j < 32; j += 8) {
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
        nums.swap(temp);
    }
}

class Solution {
   public:
    int subarrayBitwiseORs(vector<int>& arr) {
        int n = arr.size();
        int k = 0;
        for (int i = 0; i < n; i++) {
            all[k++] = arr[i];
            int a = 0;
            for (int j = i - 1; j >= 0; j--) {
                a |= arr[j];
                int b = a | arr[i];
                if (b == a) {
                    break;
                }
                all[k++] = b;
            }
        }
        radixSort(all, k);
        int c = 1;
        int cur = all[0];
        for (int i = 1; i < k; i++) {
            if (cur == all[i]) {
                continue;
            }
            cur = all[i];
            c++;
        }
        return c;
    }
};
