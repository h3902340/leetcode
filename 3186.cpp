using namespace std;


#define ll long long
const int K = 2;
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
struct Data {
    int num;
    ll sum;
};
Data dp[K + 1];

class Solution {
   public:
    long long maximumTotalDamage(vector<int>& power) {
        int n = power.size();
        for (int i = K; i >= 0; i--) {
            dp[i] = {0, 0};
        }
        radixSort(power, n);
        int a = power[0];
        ll t = a;
        int i = 1;
        for (; i <= n; i++) {
            if (i < n && power[i] == a) {
                t += a;
                continue;
            }
            int upper = a - K;
            for (int j = K; j >= 0; j--) {
                if (dp[j].num < upper) {
                    t += dp[j].sum;
                    break;
                }
            }
            t = max(t, dp[K].sum);
            for (int j = 0; j < K; j++) {
                dp[j] = dp[j + 1];
            }
            dp[K] = {a, t};
            if (i < n) {
                a = power[i];
                t = a;
            }
        }
        return dp[K].sum;
    }
};
