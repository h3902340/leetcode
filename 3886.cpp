using namespace std;


class Solution {
   public:
    int sortableIntegers(vector<int>& nums) {
        int n = nums.size();
        int res = 1;
        int x = 1;
        for (; x < n; x++) {
            if (nums[x] < nums[x - 1]) {
                res = 0;
                break;
            }
        }
        if (res == 1) {
            for (int i = 2; i <= n; i++) {
                if (n % i == 0) {
                    res += i;
                }
            }
            return res;
        }
        for (int l = 2; l <= n; l++) {
            if (n % l != 0) {
                continue;
            }
            bool fail = false;
            int a = 0;
            for (int i = 0; i < n; i += l) {
                int pre = 0;
                bool once = true;
                int mx = 0;
                for (int j = i; j < i + l; j++) {
                    mx = max(mx, nums[j]);
                    if (!once) {
                        if (nums[j] > nums[i]) {
                            fail = true;
                            break;
                        }
                    }
                    if (nums[j] < pre) {
                        if (!once) {
                            fail = true;
                            break;
                        }
                        once = false;
                        if (nums[j] < a) {
                            fail = true;
                            break;
                        }
                        if (nums[j] > nums[i]) {
                            fail = true;
                            break;
                        }
                    }
                    pre = nums[j];
                }
                if (once) {
                    if (nums[i] < a) {
                        fail = true;
                    }
                }
                if (fail) {
                    break;
                }
                a = mx;
            }
            if (!fail) {
                res += l;
            }
        }
        return res;
    }
};
