using namespace std;


const int N = 1000;
int dp[N];
class Solution
{
public:
    int maximumJumps(vector<int> &nums, int target)
    {
        int n = nums.size();
        dp[0] = 0;
        for (int j = 1; j < n; j++)
        {
            dp[j] = -1;
            for (int i = 0; i < j; i++)
            {
                if (abs(nums[j] - nums[i]) <= target && dp[i] != -1)
                {
                    dp[j] = max(dp[j], dp[i] + 1);
                }
            }
        }
        return dp[n - 1];
    }
};
