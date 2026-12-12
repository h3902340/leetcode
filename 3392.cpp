#include <vector>
using namespace std;

class Solution
{
public:
    int countSubarrays(vector<int> &nums)
    {
        int n = nums.size();
        int ans = 0;
        for (int i = 0; i < n - 2; i++)
        {
            if ((nums[i] + nums[i + 2]) << 1 == nums[i + 1])
            {
                ans++;
            }
        }
        return ans;
    }
};
