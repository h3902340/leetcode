#include <vector>


using namespace std;


class Solution {
   public:
    long long minCuttingCost(int n, int m, int k) {
        if (n > k) {
            return (long long)(n - k) * k;
        }
        if (m > k) {
            return (long long)(m - k) * k;
        }
        return 0;
    }
};
