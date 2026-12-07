#include <vector>


using namespace std;


const int N = 1e5;
int q[N];

class Solution {
   public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = nums.size();
        int l = 0;
        int r = -1;
        for (int i = 0; i < k; i++) {
            while (l <= r && q[r] < nums[i]) {
                r--;
            }
            q[++r] = nums[i];
        }
        vector<int> res(n - k + 1);
        res[0] = q[l];
        int j = 1;
        for (int i = k; i < n; i++) {
            if (q[l] == nums[i - k]) {
                l++;
            }
            while (l <= r && q[r] < nums[i]) {
                r--;
            }
            q[++r] = nums[i];
            res[j++] = q[l];
        }
        return res;
    }
};
