#include <vector>
#include <bitset>
using namespace std;

class Solution
{
public:
    bool canPartition(vector<int> &nums)
    {
        int n = nums.size();
        int sum = 0;
        for (int i = 0; i < n; i++)
        {
            sum += nums[i];
        }
        if (sum & 1)
            return false;
        sum >>= 1;
        bitset<10001> bit(1);
        for (int i = 0; i < n; i++)
        {
            bit |= bit << nums[i];
            if (bit[sum])
                return true;
        }
        return false;
    }
};
