using namespace std;


#define ll long long
class Solution {
   public:
    int minRemoval(vector<int>& nums, int k) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        int i = 0;
        int j = n - 1;
        while ((ll)nums[i] * k < nums[j]) {
            i++;
        }
        int res = i;
        for (int x = i - 1; x >= 0; x--) {
            while ((ll)nums[x] * k < nums[j]) {
                j--;
            }
            res = min(res, x + n - 1 - j);
        }
        return res;
    }
};
