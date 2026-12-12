using namespace std;


class Solution {
   public:
    vector<int> limitOccurrences(vector<int>& nums, int k) {
        int n = nums.size();
        int c = 1;
        int j = 1;
        for (int i = 1; i < n; i++) {
            if (nums[i - 1] == nums[i]) {
                c++;
            } else {
                c = 1;
            }
            if (c <= k) {
                nums[j++] = nums[i];
            }
        }
        nums.resize(j);
        return nums;
    }
};
