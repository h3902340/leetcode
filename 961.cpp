using namespace std;


class Solution {
   public:
    int repeatedNTimes(vector<int>& nums) {
        int n = nums.size();
        while (true) {
            int i = rand() % n;
            int j = (i + 1 + rand() % (n - 1)) % n;
            if (nums[i] == nums[j]) {
                return nums[i];
            }
        }
        return -1;
    }
};
