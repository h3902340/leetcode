class Solution
{
public:
    int uniqueXorTriplets(vector<int> &nums)
    {
        int n = nums.size();
        unordered_set<int> triplets;
        unordered_set<int> pairs;
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j <= i; j++)
            {
                pairs.insert(nums[i] ^ nums[j]);
            }
            for (auto p : pairs)
            {
                triplets.insert(nums[i] ^ p);
            }
        }
        return triplets.size();
    }
};