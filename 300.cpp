#include <vector>


using namespace std;


class Solution {
   public:
    int lengthOfLIS(vector<int>& nums) {
        int n = nums.size();
        int i = 0;
        for (int j = 1; j < n; j++) {
            if (nums[i] < nums[j]) {
                i++;
                nums[i] = nums[j];
            } else if (nums[i] > nums[j]) {
                int l = 0;
                int r = i;
                int max = -1;
                while (l <= r) {
                    int mid = (l + r) >> 1;
                    if (nums[mid] > nums[j]) {
                        r = mid - 1;
                    } else if (nums[mid] == nums[j]) {
                        max = mid - 1;
                        break;
                    } else {
                        max = mid;
                        l = mid + 1;
                    }
                }
                nums[max + 1] = nums[j];
            }
        }
        return i + 1;
    }
};
