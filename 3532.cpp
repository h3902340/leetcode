#include <unordered_set>
#include <vector>
using namespace std;

class Solution {
   public:
    vector<bool> pathExistenceQueries(int n, vector<int> &nums, int maxDiff,
                                      vector<vector<int>> &queries) {
        vector<int> group(n);
        group[0] = 0;
        for (int i = 1; i < n; i++) {
            if (nums[i] - nums[i - 1] > maxDiff) {
                group[i] = i;
            } else {
                group[i] = group[i - 1];
            }
        }
        int q = queries.size();
        vector<bool> ans(q);
        for (int i = 0; i < q; i++) {
            int l = queries[i][0];
            int r = queries[i][1];
            if (l > r) {
                swap(l, r);
            }
            if (group[r] <= l) {
                ans[i] = true;
            }
        }
        return ans;
    }
};
