using namespace std;


class Solution
{
public:
    vector<int> countOppositeParity(vector<int> &nums)
    {
        int n = nums.size();
        vector<int> res(n);
        int a = 0;
        for (int i = n - 2; i >= 0; i--)
        {
            if (nums[i + 1] % 2 == 0)
            {
                a++;
            }
            if (nums[i] % 2 == 0)
            {
                res[i] = n - 1 - i - a;
            }
            else
            {
                res[i] = a;
            }
        }
        return res;
    }
};
