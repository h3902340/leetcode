#include <vector>


using namespace std;


const int MOD = 1e9 + 7;
const int N = 5e4;

int dp[N + 2];
int qmax[N];
int qmin[N];

class Solution {
public:
    int countPartitions(vector<int>& nums, int k) {
        int n = nums.size();
        int lmax = 0;
        int rmax = -1;
        int lmin = 0;
        int rmin = -1;
        int i = 0;
        dp[0] = -1;
        dp[1] = 0;
        for (int j = 0; j < n; j++) {
            while (lmax <= rmax && qmax[rmax] < nums[j]) {
                rmax--;
            }
            while (lmin <= rmin && qmin[rmin] > nums[j]) {
                rmin--;
            }
            qmax[++rmax] = nums[j];
            qmin[++rmin] = nums[j];
            while (qmax[lmax] - qmin[lmin] > k) {
                if (qmax[lmax] == nums[i]) {
                    lmax++;
                }
                if (qmin[lmin] == nums[i]) {
                    lmin++;
                }
                i++;
            }
            dp[j + 2] = ((dp[j + 1] << 1) - dp[i]) % MOD;
            if (dp[j + 2] < 0) {
                dp[j + 2] += MOD;
            }
        }
        int res = dp[n + 1] - dp[n];
        if (res < 0) {
            res += MOD;
        }
        return res;
    }
};
