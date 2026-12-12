using namespace std;


class Solution {
   public:
    int countDigitOccurrences(vector<int>& nums, int digit) {
        int n = nums.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            while (nums[i] > 0) {
                int d = nums[i] % 10;
                if (d == digit) {
                    res++;
                }
                nums[i] /= 10;
            }
        }
        return res;
    }
};
