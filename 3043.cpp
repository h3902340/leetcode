using namespace std;


class Solution {
   public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        int m = arr1.size();
        int n = arr2.size();
        unordered_set<int> se;
        for (int i = 0; i < m; i++) {
            int d = arr1[i];
            while (d > 0) {
                se.insert(d);
                d /= 10;
            }
        }
        int res = 0;
        for (int i = 0; i < n; i++) {
            int d = arr2[i];
            while (d > 0 && !se.count(d)) {
                d /= 10;
            }
            int a = 0;
            while (d > 0) {
                d /= 10;
                a++;
            }
            res = max(res, a);
        }
        return res;
    }
};
