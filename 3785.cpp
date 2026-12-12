using namespace std;


class Solution {
   public:
    int minSwaps(vector<int>& nums, vector<int>& forbidden) {
        int n = nums.size();
        int can = 0;
        int cnt = 0;
        int tot = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] == forbidden[i]) {
                tot++;
                if (cnt == 0) {
                    cnt++;
                    can = nums[i];
                } else {
                    if (can == nums[i]) {
                        cnt++;
                    } else {
                        cnt--;
                    }
                }
            }
        }
        int avail = 0;
        cnt = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] == can) {
                if (forbidden[i] == can) {
                    cnt++;
                }
            } else {
                if (forbidden[i] != can) {
                    avail++;
                }
            }
        }
        if (cnt > avail) {
            return -1;
        }
        if (cnt > tot - cnt) {
            return cnt;
        }
        return (tot + 1) >> 1;
    }
};
