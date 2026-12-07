#include <vector>


using namespace std;


class Solution {
   public:
    long long putMarbles(vector<int> &weights, int k) {
        int n = weights.size();
        if (k == 1 || k == n) return 0;
        for (int i = 0; i < n - 1; ++i) {
            weights[i] += weights[i + 1];
        }
        weights.pop_back();
        --n;
        long long ans = 0;
        int j = n - 1;
        --k;
        if (k > n >> 1) {
            k = n - k;
        }
        kth_element(weights, 0, n - 1, k - 1);
        kth_element(weights, k, n - 1, n - k);
        for (int i = 0; i < k; ++i) {
            ans += weights[j--] - weights[i];
        }
        return ans;
    }

   private:
    void kth_element(vector<int> &nums, int i, int j, int k) {
        srand(time(NULL));
        int l = i + 1;
        int r = j;
        int mid = rand() % (j - i + 1) + i;
        int p = nums[mid];
        nums[mid] = nums[i];
        while (true) {
            while (l <= r) {
                if (nums[l] > p) {
                    swap(nums[l], nums[r]);
                    --r;
                } else {
                    ++l;
                }
            }
            nums[i] = nums[r];
            nums[r] = p;
            if (r == k) break;
            if (r < k) {
                i = r + 1;
            } else {
                j = r - 1;
            }
            l = i + 1;
            r = j;
            mid = rand() % (j - i + 1) + i;
            p = nums[mid];
            nums[mid] = nums[i];
        }
    }
};
