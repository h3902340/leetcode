#include <vector>


using namespace std;


class Solution {
   public:
    long long maximumValueSum(vector<int>& nums, int k,
                              vector<vector<int>>& edges) {
        int min = INT32_MAX;
        int c = 0;
        long long res = 0;
        for (auto e : nums) {
            int diff = (e ^ k) - e;
            res += e;
            if (diff >= 0) {
                res += diff;
                c++;
            }
            if (abs(diff) < min) {
                min = abs(diff);
            }
        }
        if (c & 1) {
            res -= min;
        }
        return res;
    }
};
