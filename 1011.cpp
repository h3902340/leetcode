#include <vector>


using namespace std;


class Solution {
   public:
    int shipWithinDays(vector<int>& weights, int days) {
        int n = weights.size();
        int l = 0;
        int r = 0;
        for (auto w : weights) {
            if (l < w) {
                l = w;
            }
            r += w;
        }
        int res = r;
        while (l <= r) {
            int mid = (l + r) >> 1;
            int c = 0;
            int i = 0;
            while (i < n) {
                int load = 0;
                while (i < n && load < mid) {
                    load += weights[i++];
                }
                if (load > mid) {
                    load -= weights[--i];
                }
                c++;
            }
            if (c > days) {
                l = mid + 1;
            } else {
                r = mid - 1;
                res = mid;
            }
        }
        return res;
    }
};
