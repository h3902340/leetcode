using namespace std;


class Solution {
   public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size();
        int n = nums2.size();
        if (m > n) {
            swap(nums1, nums2);
            swap(m, n);
        }
        if (m == 0) {
            int h = n >> 1;
            if (n & 1) {
                return nums2[h];
            }
            return (double)(nums2[h - 1] + nums2[h]) / 2;
        }
        int t = m + n;
        int h = (t >> 1) - 2;
        int l = -1;
        int r = m - 1;
        while (l <= r) {
            int a = (l + r) >> 1;
            int b = h - a;
            bool aOK = false;
            bool bOK = false;
            if (a == -1) {
                aOK = true;
                if (nums2[b] <= nums1[0]) {
                    bOK = true;
                }
            } else {
                if (b == -1) {
                    bOK = true;
                    if (nums1[a] <= nums2[0]) {
                        aOK = true;
                    }
                } else {
                    if (b + 1 == n || nums1[a] <= nums2[b + 1]) {
                        aOK = true;
                    }
                    if (a + 1 == m || nums2[b] <= nums1[a + 1]) {
                        bOK = true;
                    }
                }
            }
            if (aOK && bOK) {
                int right = 0;
                if (a + 1 == m) {
                    right = nums2[b + 1];
                } else if (b + 1 == n) {
                    right = nums1[a + 1];
                } else {
                    right = min(nums1[a + 1], nums2[b + 1]);
                }
                if (t & 1) {
                    return right;
                }
                int left = 0;
                if (a == -1) {
                    left = nums2[b];
                } else if (b == -1) {
                    left = nums1[a];
                } else {
                    left = max(nums1[a], nums2[b]);
                }
                return (double)(left + right) / 2;
            }
            if (aOK) {
                l = a + 1;
            } else {
                r = a - 1;
            }
        }
        return -1;
    }
};
