using namespace std;


class Solution {
   public:
    int minRemovals(vector<int>& nums, int target) {
        int n = nums.size();
        unordered_map<int, int> pre;
        unordered_map<int, int> cur;
        pre[0] = n;
        cur[0] = n;
        for (int i = 0; i < n; i++) {
            for (auto& e : pre) {
                int a = e.first ^ nums[i];
                if (cur.count(a)) {
                    cur[a] = min(cur[a], e.second - 1);
                } else {
                    cur[a] = e.second - 1;
                }
            }
            pre = cur;
        }
        if (pre.count(target)) {
            return pre[target];
        }
        return -1;
    }
};
