using namespace std;


const int U = 1e4;
int cnt[U + 1];

class Solution {
   public:
    int maximumUniqueSubarray(vector<int>& nums) {
        int n = nums.size();
        for (int i = 1; i <= U; i++) {
            cnt[i] = 0;
        }
        int i = 0;
        int dup = 0;
        int res = 0;
        int a = 0;
        for (int j = 0; j < n; j++) {
            if (cnt[nums[j]] == 1) {
                dup++;
            }
            cnt[nums[j]]++;
            a += nums[j];
            while (dup) {
                cnt[nums[i]]--;
                if (cnt[nums[i]] == 1) {
                    dup--;
                }
                a -= nums[i];
                i++;
            }
            res = max(res, a);
        }
        return res;
    }
};
