#include <vector>


using namespace std;


struct Data {
    int i;
    int v;
};
const int N = 1000;
Data st[N];
class Solution {
   public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        int m = nums1.size();
        int n = nums2.size();
        unordered_map<int, int> mp;
        for (int i = 0; i < nums2.size(); i++) {
            mp[nums2[i]] = i;
        }
        vector<int> tmp(n, -1);
        int r = 0;
        st[r] = {0, nums2[0]};
        for (int i = 1; i < n; i++) {
            while (r >= 0 && st[r].v < nums2[i]) {
                tmp[st[r].i] = nums2[i];
                r--;
            }
            st[++r] = {i, nums2[i]};
        }
        vector<int> res(m);
        for (int i = 0; i < m; i++) {
            res[i] = tmp[mp[nums1[i]]];
        }
        return res;
    }
};
