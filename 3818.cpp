using namespace std;


class Solution {
   public:
    int minimumPrefixLength(vector<int>& nums) {
        int n = nums.size();
        int i = 0;
        for (int j = 1; j < n; j++) {
            if (nums[j - 1] < nums[j]) {
                continue;
            }
            i = j;
        }
        return i;
    }
};
