using namespace std;


class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        bool ok = true;
        int j = -1;
        for (int i = 1; i < n; i++) {
            if (nums[i - 1] > nums[i]) {
                if (j != -1) {
                    ok = false;
                    break;
                }
                j = i;
            }
        }
        if (ok) {
            if (j == -1) {
                return 0;
            }
            if (nums[0] > nums[n - 1]) {
                return min(j, 2 + n - j);
            }
        }
        ok = true;
        j = -1;
        for (int i = n-2; i >=0; i--) {
            if (nums[i + 1] > nums[i]) {
                if (j != -1) {
                    ok = false;
                    break;
                }
                j = i+1;
            }
        }
        if(ok){
            if(j==-1){
                return 1;
            }
            if(nums[0]<nums[n-1]){
                return min(1+j,1+n-j);
            }
        }
        return -1;
    }
};
