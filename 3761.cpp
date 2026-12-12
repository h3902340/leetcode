using namespace std;


class Solution {
   public:
    int minMirrorPairDistance(vector<int>& nums) {
        int n = nums.size();
        unordered_map<int, int> seen;
        int res = -1;
        for (int i = 0; i < n; i++) {
            int a = 0;
            int b = nums[i];
            while (b > 0) {
                a = a * 10 + b % 10;
                b /= 10;
            }
            if (seen.count(nums[i])) {
                if (res == -1 || res > i - seen[nums[i]]) {
                    res = i - seen[nums[i]];
                }
            }
            seen[a] = i;
        }
        return res;
    }
};
