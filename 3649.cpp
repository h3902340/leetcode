using namespace std;


#define ll long long
const int BUCKET_SIZE = 256;
const int MASK = 255;
void radixSort(vector<int> &nums) {
    int n = nums.size();
    vector<int> buckets(BUCKET_SIZE);
    vector<int> temp(n);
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
        fill(buckets.begin(), buckets.end(), 0);
        nums.swap(temp);
    }
}

class Solution {
   public:
    long long perfectPairs(vector<int> &nums) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            nums[i] = abs(nums[i]);
        }
        radixSort(nums);
        ll res = 0;
        int i = 0;
        for (int j = 1; j < n; j++) {
            int a = nums[i];
            int b = nums[j];
            while (b - a > a) {
                i++;
                a = nums[i];
            }
            res += j - i;
        }
        return res;
    }
};
