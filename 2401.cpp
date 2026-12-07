#include <vector>
using namespace std;

class Solution
{
public:
    int longestNiceSubarray(vector<int> &nums)
    {
        int n = nums.size();
        int bits = 0;
        int i = 0;
        int j = 0;
        int max = 0;
        for (j = 0; j < n; j++)
        {
            while (bits & nums[j])
            {
                bits -= nums[i];
                i++;
            }
            bits += nums[j];
            int current = j - i + 1;
            if (current > max)
            {
                max = current;
            }
        }
        return max;
    }
};
