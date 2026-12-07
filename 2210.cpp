using namespace std;


class Solution {
   public:
    int countHillValley(vector<int>& nums) {
        int n = nums.size();
        int c = 0;
        int a = nums[0];
        int i = 1;
        while (i < n && a == nums[i]) {
            i++;
        }
        if (i == n) {
            return c;
        }
        bool isHill = false;
        if (a < nums[i]) {
            isHill = true;
        }
        a = nums[i];
        i++;
        for (; i < n; i++) {
            while (i < n && a == nums[i]) {
                i++;
            }
            if (i == n) {
                break;
            }
            if (isHill) {
                if (a > nums[i]) {
                    c++;
                    isHill = !isHill;
                }
            } else {
                if (a < nums[i]) {
                    c++;
                    isHill = !isHill;
                }
            }
            a = nums[i];
        }
        return c;
    }
};
