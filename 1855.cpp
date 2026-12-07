using namespace std;


class Solution {
   public:
    int maxDistance(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size();
        int n = nums2.size();
        int i = 0;
        int res = 0;
        for (int j = 0; j < n; j++) {
            while (i < m && i <= j && nums1[i] > nums2[j]) {
                i++;
            }
            if (i == m) {
                break;
            }
            if (i <= j && nums1[i] <= nums2[j]) {
                res = max(res, j - i);
            }
        }
        return res;
    }
};
