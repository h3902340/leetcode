using namespace std;


#define ll long long
class Solution {
   public:
    long long zeroFilledSubarray(vector<int>& nums) {
        int n = nums.size();
        ll res = 0;
        int c = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] == 0) {
                c++;
                res += c;
            } else {
                c = 0;
            }
        }
        return res;
    }
};
