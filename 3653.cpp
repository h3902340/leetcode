using namespace std;


#define ll long long
const int MOD = 1e9 + 7;
class Solution {
   public:
    int xorAfterQueries(vector<int>& nums, vector<vector<int>>& queries) {
        for (auto& q : queries) {
            int l = q[0];
            int r = q[1];
            int k = q[2];
            int v = q[3];
            int idx = l;
            while (idx <= r) {
                nums[idx] = (ll)nums[idx] * v % MOD;
                idx += k;
            }
        }
        int res = 0;
        for (auto e : nums) {
            res ^= e;
        }
        return res;
    }
};
