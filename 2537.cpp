#include <vector>
#include <unordered_set>
using namespace std;

class Solution
{
public:
    long long countGood(vector<int> &nums, int k)
    {
        int n = nums.size();
        unordered_map<int, int> map;
        int j = 0;
        long long ans = 0;
        for (int i = 0; i < n; i++)
        {
            k -= map[nums[i]]++;
            while (k <= 0)
            {
                k += --map[nums[j++]];
            }
            ans += j;
        }
        return ans;
    }
};
