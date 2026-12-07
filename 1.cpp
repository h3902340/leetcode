#include <vector>
#include <unordered_set>
using namespace std;

class Solution
{
public:
    vector<int> twoSum(vector<int> &nums, int target)
    {
        unordered_map<int, int> set;
        vector<int> ans;
        for (int i = 0; nums.size(); i++)
        {
            auto findit = set.find(target - nums[i]);
            if (findit == set.end())
            {
                set[nums[i]] = i;
            }
            else
            {
                ans = {findit->second, i};
                break;
            }
        }
        return ans;
    }
};
