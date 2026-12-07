#include <vector>


using namespace std;


class Solution {
   public:
    int minEatingSpeed(vector<int>& piles, int h) {
        int n = piles.size();
        int max = piles[0];
        for (int i = 1; i < n; i++) {
            if (max < piles[i]) {
                max = piles[i];
            }
        }
        int l = 1;
        int r = max;
        int min = r;
        while (l <= r) {
            int mid = (l + r) >> 1;
            long long c = 0;
            for (int i = 0; i < n; i++) {
                c += (piles[i] - 1) / mid + 1;
            }
            if (c > h) {
                l = mid + 1;
            } else {
                r = mid - 1;
                min = mid;
            }
        }
        return min;
    }
};
