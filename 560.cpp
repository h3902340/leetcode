using namespace std;


class Solution {
   public:
    int subarraySum(vector<int>& nums, int k) {
        int n = nums.size();
        unordered_map<int, int> freq;
        freq[nums[0]]++;
        for (int i = 1; i < n; i++) {
            nums[i] += nums[i - 1];
            freq[nums[i]]++;
        }

        int res = freq[k];
        if (k == 0) {
            for (auto f : freq) {
                res += f.second * (f.second - 1) >> 1;
            }
        } else {
            for (int i = 0; i < n; i++) {
                int right = nums[i] + k;
                res += freq[right];
                freq[nums[i]]--;
            }
        }
        return res;
    }
};
