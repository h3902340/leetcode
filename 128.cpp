#include <vector>


using namespace std;


const int BUCKET_SIZE = 256;
const int MASK = 255;
const int BIAS = 0x80000000;

class Solution {
   public:
    int longestConsecutive(vector<int> &nums) {
        int n = nums.size();
        if (n == 0) return 0;
        radixSort(nums, n);
        int res = 1;
        int len = 1;
        for (int i = 0; i < n; i++) {
            while (i + 1 < n && nums[i + 1] == nums[i]) {
                i++;
            }
            if (i == n - 1) break;
            if (nums[i] + 1 == nums[i + 1]) {
                len++;
            } else {
                if (res < len) {
                    res = len;
                }
                len = 1;
            }
        }
        if (res < len) {
            res = len;
        }
        return res;
    }
    void radixSort(vector<int> &nums, int n) {
        for (int i = 0; i < n; i++) {
            nums[i] ^= BIAS;
        }
        vector<int> buckets(BUCKET_SIZE);
        vector<int> temp(n);
        for (int j = 0; j < 32; j += 8) {
            for (auto &e : nums) {
                buckets[(e >> j) & MASK]++;
            }
            for (int i = 1; i < BUCKET_SIZE; i++) {
                buckets[i] += buckets[i - 1];
            }
            for (int i = n - 1; i >= 0; i--) {
                temp[--buckets[(nums[i] >> j) & MASK]] = nums[i];
            }
            fill(buckets.begin(), buckets.end(), 0);
            nums.swap(temp);
        }
        for (int i = 0; i < n; i++) {
            nums[i] ^= BIAS;
        }
    }
};
