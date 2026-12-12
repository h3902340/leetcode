using namespace std;


const int N = 1e5;
int buf[N];

class Solution {
   public:
    int longestSubsequence(vector<int>& nums) {
        int n = nums.size();
        int hi = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] == 0) {
                continue;
            }
            int a = 32 - __builtin_clz(nums[i]);
            if (hi < a) {
                hi = a;
            }
        }
        int res = 0;
        for (int j = 0; j < hi; j++) {
            int k = 0;
            for (int i = 0; i < n; i++) {
                if (nums[i] & (1 << j)) {
                    buf[k++] = nums[i];
                }
            }
            int a = lengthOfLIS(k);
            if (res < a) {
                res = a;
            }
        }
        return res;
    }
    int lengthOfLIS(int n) {
        if (n == 0) {
            return 0;
        }
        int i = 0;
        for (int j = 1; j < n; j++) {
            if (buf[i] < buf[j]) {
                i++;
                buf[i] = buf[j];
            } else if (buf[i] > buf[j]) {
                int l = 0;
                int r = i;
                int max = -1;
                while (l <= r) {
                    int mid = (l + r) >> 1;
                    if (buf[mid] > buf[j]) {
                        r = mid - 1;
                    } else if (buf[mid] == buf[j]) {
                        max = mid - 1;
                        break;
                    } else {
                        max = mid;
                        l = mid + 1;
                    }
                }
                buf[max + 1] = buf[j];
            }
        }
        return i + 1;
    }
};
