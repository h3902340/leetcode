#define ll long long
class Solution {
public:
    vector<int> findErrorNums(vector<int>& nums) {
        int n = nums.size();
        vector<int> res(2);
        int a = 0;
        ll b = 0;
        for (int i = 0; i < n; i++) {
            a += nums[i] - (i + 1);
            b += (ll)nums[i] * nums[i] - (i + 1) * (i + 1);
        }
        res[0] = (b / a + a) >> 1;
        res[1] = (b / a - a) >> 1;
        return res;
    }
};