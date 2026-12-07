using namespace std;


const int N = 16;
const int U = 1 << 17;
int dp[U];

class Solution {
   public:
    int countMaxOrSubsets(vector<int>& nums) {
        int n = nums.size();
        int max = 0;
        for (int i = 1; i < U; i++) {
            dp[i] = 0;
        }
        dp[0] = 1;
        for (int i = 0; i < n; i++) {
            for (int j = max; j >= 0; j--) {
                dp[nums[i] | j] += dp[j];
            }
            max |= nums[i];
        }
        return dp[max];
    }
};
