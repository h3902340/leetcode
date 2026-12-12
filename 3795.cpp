using namespace std;


#define ll long long
const int U = 1e5;
int mp[U + 1];
class Solution {
   public:
    int minLength(vector<int>& nums, int k) {
        int n = nums.size();
        int j = 0;
        ll sum = 0;
        int res = -1;
        for (int i = 0; i < n; i++) {
            mp[nums[i]] = 0;
        }
        for (int i = 0; i < n; i++) {
            if (mp[nums[i]] == 0) {
                sum += nums[i];
            }
            mp[nums[i]]++;
            while (sum >= k) {
                if (mp[nums[j]] == 1) {
                    if (sum - nums[j] < k) {
                        break;
                    }
                    sum -= nums[j];
                }
                mp[nums[j]]--;
                j++;
            }
            if (sum >= k) {
                int l = i - j + 1;
                if (res == -1 || res > l) {
                    res = l;
                }
            }
        }
        return res;
    }
};
