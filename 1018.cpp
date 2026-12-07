using namespace std;


class Solution {
   public:
    vector<bool> prefixesDivBy5(vector<int>& nums) {
        int n = nums.size();
        int a = 0;
        vector<bool> res(n);
        for (int i = 0; i < n; i++) {
            a = ((a << 1) + nums[i]) % 5;
            res[i] = a == 0;
        }
        return res;
    }
};
