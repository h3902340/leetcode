using namespace std;


#define ll long long
const int N = 1e5;
const int U = 1e5;
int mp[U + 1];
class Solution
{
public:
    long long minArraySum(vector<int> &nums)
    {
        int n = nums.size();
        int mx = 0;
        for (int i = 0; i < n; i++)
        {
            mp[nums[i]]++;
            mx = max(mx, nums[i]);
        }
        ll res = 0;
        for (int i = 1; i <= mx; i++)
        {
            if (mp[i] == 0)
            {
                continue;
            }
            for (int j = i; j <= mx; j += i)
            {
                res += (ll)mp[j] * i;
                mp[j] = 0;
            }
        }
        return res;
    }
};
