using namespace std;


#define ll long long
class Solution {
   public:
    long long minOperations(vector<int>& nums) {
        int n = nums.size();
        ll x = 0;
        for (int i = 1; i < n; i++) {
            if (nums[i - 1] > nums[i]) {
                x += nums[i - 1] - nums[i];
            }
        }
        return x;
    }
};
