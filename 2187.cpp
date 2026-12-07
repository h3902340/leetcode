#include <vector>


using namespace std;


class Solution {
   public:
    long long minimumTime(vector<int>& time, int totalTrips) {
        long long l = INT32_MAX;
        for (auto t : time) {
            if (l > t) {
                l = t;
            }
        }
        long long r = totalTrips * l;
        long long res = r;
        while (l <= r) {
            long long mid = (l + r) >> 1;
            long long c = 0;
            for (auto t : time) {
                c += mid / t;
            }
            if (c < totalTrips) {
                l = mid + 1;
            } else {
                r = mid - 1;
                res = mid;
            }
        }
        return res;
    }
};
