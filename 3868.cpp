using namespace std;


class Solution {
   public:
    int minCost(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        unordered_map<int, int> mp1;
        unordered_map<int, int> mp2;
        for (int i = 0; i < n; i++) {
            mp1[nums1[i]]++;
            mp2[nums2[i]]++;
        }
        int d = 0;
        for (int i = 0; i < n; i++) {
            if ((mp1[nums1[i]] + mp2[nums1[i]]) % 2 == 1) {
                return -1;
            }
            d += abs(mp1[nums1[i]] - mp2[nums1[i]]);
            mp1[nums1[i]] = 0;
            mp2[nums1[i]] = 0;
            if ((mp1[nums2[i]] + mp2[nums2[i]]) % 2 == 1) {
                return -1;
            }
            d += abs(mp1[nums2[i]] - mp2[nums2[i]]);
            mp1[nums2[i]] = 0;
            mp2[nums2[i]] = 0;
        }
        return d >> 2;
    }
};
