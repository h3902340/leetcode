#include <unordered_map>
#include <vector>
using namespace std;

class Solution {
   public:
    vector<int> arrayChange(vector<int>& nums,
                            vector<vector<int>>& operations) {
        int n = nums.size();
        int m = operations.size();
        unordered_map<int, int> mp;
        for (int i = 0; i < n; i++) {
            mp[nums[i]] = i;
        }
        for (int i = 0; i < m; i++) {
            int u = operations[i][0];
            int v = operations[i][1];
            if (mp.find(u) != mp.end()) {
                int idx = mp[u];
                nums[idx] = v;
                mp.erase(u);
                mp[v] = idx;
            }
        }
        return nums;
    }
};
