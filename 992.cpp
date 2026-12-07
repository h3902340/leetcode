#include <vector>


using namespace std;


const int NUM = 2e4;
int mp[NUM + 1];

class Solution {
   public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        return atMostK(nums, k) - atMostK(nums, k - 1);
    }
    int atMostK(vector<int>& nums, int k) {
        int n = nums.size();
        int max = nums[0];
        for (int j = 0; j < n; j++) {
            if (max < nums[j]) {
                max = nums[j];
            }
        }
        for (int j = 1; j <= max; j++) {
            mp[j] = 0;
        }
        int i = 0;
        int res = 0;
        int keys = 0;
        for (int j = 0; j < n; j++) {
            if (mp[nums[j]] == 0) {
                keys++;
            }
            mp[nums[j]]++;
            while (keys > k) {
                mp[nums[i]]--;
                if (mp[nums[i]] == 0) {
                    keys--;
                }
                i++;
            }
            res += j - i + 1;
        }
        return res;
    }
};
