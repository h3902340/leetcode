using namespace std;


const int N = 5e4;
int cnt[N];
class Solution {
   public:
    int maximumAND(vector<int>& nums, int k, int m) {
        int n = nums.size();
        int res = 0;
        for (int mask = 1 << 30; mask > 0; mask >>= 1) {
            res ^= mask;
            for (int i = 0; i < n; i++) {
                int r = ~nums[i] & res;
                if (r == 0) {
                    cnt[i] = 0;
                } else {
                    int b = 32 - __builtin_clz(r);
                    int c = b == 31 ? INT32_MAX : (1 << b) - 1;
                    cnt[i] = (res & c) - (nums[i] & c);
                }
            }
            if (m < n) {
                nth_element(begin(cnt), begin(cnt) + m, begin(cnt) + n);
            }
            int a = 0;
            for (int i = 0; i < m; i++) {
                a += cnt[i];
                if (a > k) {
                    res ^= mask;
                    break;
                }
            }
        }
        return res;
    }
};
