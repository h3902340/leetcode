using namespace std;


const int U = 1e5;
int cnt[(U << 1) + 1];

class Solution {
   public:
    int centeredSubarrays(vector<int>& nums) {
        int n = nums.size();
        for (int i = 0; i < n; i++) {
            cnt[nums[i] + U] = 0;
        }
        int res = 0;
        int s = 0;
        for (int i = 0; i < n; i += 2) {
            for (int j = i; j < n; j++) {
                cnt[nums[j] + U]++;
                s += nums[j];
                if (s > U || s < -U) {
                    continue;
                }
                if (cnt[s + U] > 0) {
                    res++;
                }
            }
            cnt[nums[i] + U]--;
            s -= nums[i];
            for (int j = n - 1; j > i; j--) {
                if (s <= U && s >= -U) {
                    if (cnt[s + U] > 0) {
                        res++;
                    }
                }
                cnt[nums[j] + U]--;
                s -= nums[j];
            }
        }
        return res;
    }
};
