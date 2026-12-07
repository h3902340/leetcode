#include <vector>
using namespace std;

class Solution
{
public:
    bool divideArray(vector<int> &nums)
    {
        int n = nums.size();
        bool arr[501] = {0};

        for (int i = 0; i < n; i++)
        {
            arr[nums[i]] = !arr[nums[i]];
        }
        bool result = true;
        for (int i = 0; i < 501; i++)
        {
            result &= !arr[i];
        }
        return result;
    }
};
