#include <vector>


using namespace std;


class Solution {
   public:
    bool canMakeEqual(vector<int>& nums, int k) {
        return f(nums, k, 1) || f(nums, k, -1);
    }
    bool f(vector<int>& nums, int k, int a) {
        int n = nums.size();
        int c = 0;
        vector<int> indexes;
        for (int i = 0; i < n; i++) {
            if (nums[i] == a) {
                c++;
                indexes.push_back(i);
            }
        }
        if (c & 1) return false;
        int d = 0;
        for (int i = 0; i < indexes.size(); i += 2) {
            d += indexes[i + 1] - indexes[i];
        }
        if (d > k) {
            return false;
        }
        return true;
    }
};
