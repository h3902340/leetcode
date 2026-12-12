#include <string>
#include <vector>
using namespace std;
#define ll long long
class Solution {
   public:
    int minimumAverageDifference(vector<int>& nums) {
        int n = nums.size();
        ll sum = 0;
        for (int i = 0; i < n; i++) {
            sum += nums[i];
        }
        int min_diff = INT_MAX;
        int result = -1;
        ll a = 0;
        for (int i = 0; i < n - 1; i++) {
            a += nums[i];
            int diff = abs(a / (i + 1) - (sum - a) / (n - i - 1));
            if (diff < min_diff) {
                min_diff = diff;
                result = i;
            }
        }
        if (min_diff > abs(sum / n)) {
            result = n - 1;
        }
        return result;
    }
};
