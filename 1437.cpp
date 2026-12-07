using namespace std;


class Solution {
   public:
    bool kLengthApart(vector<int>& nums, int k) {
        int n = nums.size();
        int j = -1;
        for (int i = 0; i < n; i++) {
            if (nums[i] == 0) {
                if (j != -1) {
                    j++;
                }
            } else {
                if (j != -1) {
                    if (j < k) {
                        return false;
                    }
                }
                j = 0;
            }
        }
        return true;
    }
};
