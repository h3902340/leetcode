#include <vector>


using namespace std;


class Solution {
   public:
    int longestOnes(vector<int>& nums, int k) {
        int n = nums.size();
        int c = 0;
        int i = 0;
        for (int j = 0; j < n; j++) {
            c += !nums[j];
            // lee's trick
            if (c > k) {
                c -= !nums[i];
                i++;
            }
        }
        return n - i;
    }
};
