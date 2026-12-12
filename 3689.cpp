using namespace std;


#define ll long long

class Solution {
   public:
    long long maxTotalValue(vector<int>& nums, int k) {
        int n = nums.size();
        int max = -1;
        int min = 1e9 + 1;
        for (int i = 0; i < n; i++) {
            if (max < nums[i]) {
                max = nums[i];
            }
            if (min > nums[i]) {
                min = nums[i];
            }
        }
        return (ll)(max - min) * k;
    }
};
