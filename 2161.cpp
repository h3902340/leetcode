#include <vector>
using namespace std;

class Solution
{
public:
    vector<int> pivotArray(vector<int> &nums, int pivot)
    {
        int n = nums.size();
        vector<int> radices(3);
        for (int i = 0; i < n; i++)
        {
            int radixIndex = (nums[i] < pivot) + ((nums[i] == pivot) << 1);
            radices[radixIndex]++;
        }
        radices[2] += radices[1];
        radices[0] = 0;
        vector<int> ans(n);
        for (int i = 0; i < n; i++)
        {
            int radixIndex = (nums[i] == pivot) + ((nums[i] > pivot) << 1);
            ans[radices[radixIndex]] = nums[i];
            radices[radixIndex]++;
        }
        return ans;
    }
};
