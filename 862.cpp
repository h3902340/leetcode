using namespace std;


#define ll long long
struct Data {
    ll u;
    int i;
};
const int N = 1e5;
Data minDeque[N + 1];
class Solution {
   public:
    int shortestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        int res = -1;
        int l = 0;
        int r = 0;
        minDeque[r] = {0, -1};
        ll sum = 0;
        int i = 0;
        for (int j = 0; j < n; j++) {
            sum += nums[j];
            if (sum - minDeque[l].u >= k) {
                while (l <= r && sum - minDeque[l].u >= k) {
                    l++;
                }
                l--;
                int len = j - minDeque[l].i;
                if (res == -1 || res > len) {
                    res = len;
                }
            }
            while (r >= l && minDeque[r].u > sum) {
                r--;
            }
            minDeque[++r] = {sum, j};
        }
        return res;
    }
};
