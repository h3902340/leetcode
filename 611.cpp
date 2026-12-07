using namespace std;


const int U = 1000;
int cnt[U + 1];

class Solution {
   public:
    int triangleNumber(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i <= U; i++) {
            cnt[i] = 0;
        }
        int lo = U + 1;
        int hi = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] == 0) {
                continue;
            }
            cnt[nums[i]]++;
            if (lo > nums[i]) {
                lo = nums[i];
            }
            if (hi < nums[i]) {
                hi = nums[i];
            }
        }
        int res = 0;
        for (int k = lo; k <= hi; k++) {
            int i = 2;
            int j = k - 1;
            int c = 0;
            while (i <= j) {
                int b = cnt[j] - cnt[j - 1];
                if (b > 0) {
                    c += (cnt[j - 1] - cnt[i - 1]) * b + (b * (b - 1) >> 1);
                }
                i++;
                j--;
            }
            res += c * cnt[k];
            int t = cnt[k] * (cnt[k] - 1) >> 1;
            res += cnt[k - 1] * t;
            res += t * (cnt[k] - 2) / 3;
            cnt[k] += cnt[k - 1];
        }
        return res;
    }
};
