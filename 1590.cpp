using namespace std;


class Solution {
   public:
    int minSubarray(vector<int>& nums, int p) {
        int n = nums.size();
        int a = 0;
        for (int i = 0; i < n; i++) {
            a = (a + nums[i]) % p;
            nums[i] = a;
        }
        if (a == 0) {
            return 0;
        }
        unordered_map<int, int> mp;
        mp[0] = -1;
        int res = n;
        for (int i = 0; i < n; i++) {
            mp[nums[i]] = i;
            int r = nums[i] - a;
            if (r < 0) {
                r += p;
            }
            if (mp.count(r)) {
                res = min(res, i - mp[r]);
            }
        }
        if (res == n) {
            return -1;
        }
        return res;
    }
};
