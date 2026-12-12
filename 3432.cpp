using namespace std;


class Solution {
   public:
    int countPartitions(vector<int>& nums) {
        int n = nums.size();
        bool isOdd = false;
        for (int i = 0; i < n; i++) {
            isOdd ^= (nums[i] & 1);
        }
        if (isOdd) {
            return 0;
        }
        return n - 1;
    }
};
