using namespace std;


#define ll long long
const int N = 1e5;
ll pre[N];
ll suf[N];
class Solution
{
public:
    vector<int> minCost(vector<int> &nums, vector<vector<int>> &queries)
    {
        int n = nums.size();
        int q = queries.size();
        pre[0] = 0;
        pre[1] = 1;
        for (int i = 1; i < n - 1; i++)
        {
            int a = abs(nums[i] - nums[i - 1]);
            int b = abs(nums[i] - nums[i + 1]);
            if (a <= b)
            {
                pre[i + 1] = pre[i] + b;
            }
            else
            {
                pre[i + 1] = pre[i] + 1;
            }
        }
        suf[n - 1] = 0;
        suf[n - 2] = 1;
        for (int i = n - 2; i > 0; i--)
        {
            int a = abs(nums[i] - nums[i - 1]);
            int b = abs(nums[i] - nums[i + 1]);
            if (a > b)
            {
                suf[i - 1] = suf[i] + a;
            }
            else
            {
                suf[i - 1] = suf[i] + 1;
            }
        }
        vector<int> res(q);
        for (int i = 0; i < q; i++)
        {
            int l = queries[i][0];
            int r = queries[i][1];
            if (l < r)
            {
                res[i] = pre[r] - pre[l];
            }
            else
            {
                res[i] = suf[r] - suf[l];
            }
        }
        return res;
    }
};
