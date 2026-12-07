#include <unordered_set>
#include <vector>


using namespace std;


class Solution {
   public:
    bool containsDuplicate(vector<int>& nums) {
        unordered_set<int> set;
        for (auto e : nums) {
            if (set.count(e)) return true;
            set.insert(e);
        }
        return false;
    }
};
