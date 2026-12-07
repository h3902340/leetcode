#include <vector>


using namespace std;


class Solution {
   public:
    int differenceOfSums(int n, int m) {
        int k = n / m;
        return n * (n + 1) / 2 - m * k * (k + 1);
    }
};
