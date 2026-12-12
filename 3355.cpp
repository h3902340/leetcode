#include <vector>


using namespace std;


const int NMAX = 1e5;
int prefix[NMAX + 1];
class Solution {
   public:
    bool isZeroArray(vector<int>& nums, vector<vector<int>>& queries) {
        int n = nums.size();
        int m = queries.size();
        for (int i = 0; i <= n; i++) {
            prefix[i] = 0;
        }
        for (int i = 0; i < m; i++) {
            prefix[queries[i][0]]++;
            prefix[queries[i][1] + 1]--;
        }
        if (prefix[0] < nums[0]) return false;
        for (int i = 1; i < n; i++) {
            prefix[i] += prefix[i - 1];
            if (prefix[i] < nums[i]) return false;
        }
        return true;
    }
};
