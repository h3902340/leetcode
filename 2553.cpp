using namespace std;


int buf[6];
class Solution
{
public:
    vector<int> separateDigits(vector<int> &nums)
    {
        int n = nums.size();
        vector<int> res;
        for (int i = 0; i < n; i++)
        {
            int j = 0;
            while (nums[i] > 0)
            {
                buf[j++] = nums[i] % 10;
                nums[i] /= 10;
            }
            while (j--)
            {
                res.push_back(buf[j]);
            }
        }
        return res;
    }
};
