using namespace std;


#define ll long long
const int N = 2e5;
const int BUCKET_SIZE = 256;
const int MASK = 255;
int buckets[BUCKET_SIZE];
vector<int> temp(N);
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
    long long maximumHappinessSum(vector<int>& happiness, int k) {
        int n = happiness.size();
        radixSort(happiness, n);
        ll res = 0;
        int j = 0;
        for (int i = n - 1; i >= n - k; i--) {
            int d = happiness[i] - j++;
            if (d <= 0) {
                break;
            }
            res += d;
        }
        return res;
    }
};
