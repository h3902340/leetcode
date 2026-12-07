#include <vector>
using namespace std;

class Solution
{
public:
    long long countSubarrays(vector<int> &nums, int k)
    {
        int n = nums.size();
        int max = 0;
        for (int i = 0; i < n; i++)
        {
            if (nums[i] > max)
            {
                max = nums[i];
            }
        }
        int j = 0;
        int c = 0;
        long long ans = 0;
        for (int i = 0; i < n; i++)
        {
            if (nums[i] == max)
            {
                c++;
            }
            while (c >= k)
            {
                if (nums[j] == max)
                {
                    c--;
                }
                j++;
            }
            ans += j;
        }
        return ans;
    }
};
