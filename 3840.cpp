using namespace std;


#define ll long long
class Solution {
   public:
    long long rob(vector<int>& nums, vector<int>& colors) {
        int n = nums.size();
        ll a = nums[0];
        ll b = 0;
        for (int i = 1; i < n; i++) {
            if (colors[i - 1] == colors[i]) {
                ll t = b;
                b = max(a, t);
                a = t + nums[i];
            } else {
                ll t = b;
                b = max(a, t);
                a = max(a, t) + nums[i];
            }
        }
        return max(a, b);
    }
};
