#include <vector>
using namespace std;

class Solution
{
public:
    int minimumOperations(vector<int> &nums)
    {
        int n = nums.size();
        int map[101]{0};
        for (int i = n - 1; i >= 0; i--)
        {
            if (map[nums[i]])
            {
                return (i / 3) + 1;
            }
            map[nums[i]] = 1;
        }
        return 0;
    }
};
