using namespace std;


#define ll long long
class Solution {
   public:
    long long bowlSubarrays(vector<int>& nums) {
        int n = nums.size();
        ll res = 0;
        int i = 0;
        for (int j = 1; j < n; j++) {
            while (nums[i] < nums[j]) {
                i--;
                if (i >= 0) {
                    res++;
                } else {
                    break;
                }
            }
            nums[++i] = nums[j];
        }
        return res;
    }
};
