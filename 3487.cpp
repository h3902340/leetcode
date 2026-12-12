#include <unordered_set>
#include <vector>


using namespace std;


class Solution {
   public:
    int maxSum(vector<int>& nums) {
        int sum = 0;
        int max = INT32_MIN;
        bool allNonPos = true;
        unordered_set<int> set;
        for (auto e : nums) {
            if (max < e) {
                max = e;
            }
            if (set.count(e)) continue;
            if (e <= 0) continue;
            allNonPos = false;
            set.insert(e);
            sum += e;
        }
        if (allNonPos) {
            return max;
        }
        return sum;
    }
};
