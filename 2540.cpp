using namespace std;


class Solution {
   public:
    int getCommon(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size();
        int n = nums2.size();
        int i = 0;
        int j = 0;
        while (i < m && j < n) {
            while (i < m && nums1[i] < nums2[j]) {
                i++;
            }
            while (i < m && j < n && nums1[i] > nums2[j]) {
                j++;
            }
            if (i < m && j < n && nums1[i] == nums2[j]) {
                return nums1[i];
            }
        }
        return -1;
    }
};
