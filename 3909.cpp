using namespace std;


#define ll long long
class Solution {
   public:
    int compareBitonicSums(vector<int>& nums) {
        int n = nums.size();
        ll s1 = nums[0];
        int i = 1;
        for (; i < n; i++) {
            if (nums[i - 1] > nums[i]) {
                break;
            }
            s1 += nums[i];
        }
        ll s2 = nums[i - 1];
        for (; i < n; i++) {
            s2 += nums[i];
        }
        if (s1 > s2) {
            return 0;
        }
        if (s1 < s2) {
            return 1;
        }
        return -1;
    }
};
