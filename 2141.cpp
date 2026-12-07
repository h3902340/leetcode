using namespace std;


#define ll long long
const int BIT = 8;
const int TOTAL_BIT = 32;
const int BUCKET_SIZE = 1 << BIT;
const int MASK = BUCKET_SIZE - 1;
int buckets[BUCKET_SIZE];
void radixSort(vector<int>& nums, int n) {
    vector<int> temp(n);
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

class Solution {
   public:
    long long maxRunTime(int n, vector<int>& batteries) {
        int b = batteries.size();
        radixSort(batteries, b);
        ll a = 0;
        for (int i = 0; i < b - n; i++) {
            a += batteries[i];
        }
        int l = 1;
        for (int i = b - n + 1; i < b; i++) {
            int d = batteries[i] - batteries[i - 1];
            ll h = a / l;
            if (h <= d) {
                return h + batteries[i - 1];
            }
            a -= (ll)d * l;
            l++;
        }
        return a / l + batteries[b - 1];
    }
};
