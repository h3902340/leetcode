using namespace std;


const int N = 1e5;
int arr[N];
int lengthOfLIS(int n)
{
    if (n == 0)
    {
        return 0;
    }
    int i = 0;
    for (int j = 1; j < n; j++)
    {
        if (arr[i] <= arr[j])
        {
            i++;
            arr[i] = arr[j];
        }
        else if (arr[i] > arr[j])
        {
            int l = 0;
            int r = i;
            int max = -1;
            while (l <= r)
            {
                int mid = (l + r) >> 1;
                if (arr[mid] > arr[j])
                {
                    r = mid - 1;
                }
                else
                {
                    max = mid;
                    l = mid + 1;
                }
            }
            arr[max + 1] = arr[j];
        }
    }
    return i + 1;
}
vector<int> mp[N + 1];
class Solution
{
public:
    int maxFixedPoints(vector<int> &nums)
    {
        int n = nums.size();
        int mx = 0;
        for (int i = 0; i < n; i++)
        {
            if (nums[i] <= i)
            {
                mp[nums[i]].push_back(i - nums[i]);
            }
            mx = max(mx, nums[i]);
        }
        int k = 0;
        for (int i = 0; i <= mx; i++)
        {
            for (int j = mp[i].size() - 1; j >= 0; j--)
            {
                arr[k++] = mp[i][j];
            }
            mp[i].clear();
        }
        return lengthOfLIS(k);
    }
};
