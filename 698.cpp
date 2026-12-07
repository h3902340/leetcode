#include <vector>


using namespace std;


struct Data {
    int mask;
    int sum;
    int index;
};
const int NMAX = 16;
Data s[1 << NMAX];
bool memo[1 << NMAX];

class Solution {
   public:
    bool canPartitionKSubsets(vector<int>& nums, int k) {
        int n = nums.size();
        sort(nums.begin(), nums.end());
        int total = 0;
        for (int i = 0; i < n; i++) {
            total += nums[i];
        }
        if (total % k != 0) {
            return false;
        }
        for (int i = 0; i < (1 << n); i++) {
            memo[i] = false;
        }
        int target = total / k;
        int used = 1;
        int allUsed = (1 << n) - 1;
        int t = 0;
        s[t].mask = used;
        s[t].sum = nums[0];
        s[t].index = 0;
        while (t >= 0) {
            Data top = s[t--];
            if (memo[top.mask]) {
                continue;
            }
            memo[top.mask] = true;
            if (top.sum == target) {
                if (top.mask == allUsed) {
                    return true;
                }
                top.sum = 0;
                top.index = 0;
            }
            for (int i = top.index + 1; i < n; i++) {
                int m = 1 << i;
                if (top.mask & m) {
                    continue;
                }
                int sum = top.sum + nums[i];
                if (sum > target) {
                    break;
                }
                t++;
                s[t].mask = top.mask | m;
                s[t].sum = sum;
                s[t].index = i;
            }
        }
        return false;
    }
};
