#include <map>
#include <vector>


using namespace std;


#define ll long long
const int BUCKET_SIZE = 64;
const int MASK = 63;
int buckets[BUCKET_SIZE];
const int N = 1e5;
ll prefix[N];
class Solution {
   public:
    int maxFrequency(vector<int>& nums, int k) {
        int n = nums.size();
        radixSort(nums);
        int i = 0;
        ll sum = 0;
        for (int j = 0; j < n; j++) {
            // lee's trick
            ll diff = (ll)(j - i) * nums[j] - sum;
            if (diff > k) {
                sum -= nums[i];
                i++;
            }
            sum += nums[j];
        }
        return n - i;
    }
    void radixSort(vector<int>& nums) {
        int n = nums.size();
        vector<int> temp(n);
        int max = BUCKET_SIZE - 1;
        for (int j = 0; j < 18; j += 6) {
            for (int i = 0; i <= max; i++) {
                buckets[i] = 0;
            }
            for (auto& e : nums) {
                int index = (e >> j) & MASK;
                buckets[index]++;
                if (max < index) {
                    max = index;
                }
            }
            for (int i = 1; i <= max; i++) {
                buckets[i] += buckets[i - 1];
            }
            for (int i = n - 1; i >= 0; i--) {
                temp[--buckets[(nums[i] >> j) & MASK]] = nums[i];
            }
            nums.swap(temp);
        }
    }
};
