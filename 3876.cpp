using namespace std;


class Solution {
   public:
    bool uniformArray(vector<int>& nums1) {
        int n = nums1.size();
        bool allEven = true;
        int mn = INT32_MAX;
        for (int i = 0; i < n; i++) {
            mn = min(mn, nums1[i]);
            if (nums1[i] & 1) {
                allEven = false;
            }
        }
        if (mn & 1) {
            return true;
        }
        return allEven;
    }
};
