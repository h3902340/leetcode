using namespace std;


class Solution {
   public:
    bool isPowerOfFour(int n) {
        return __builtin_popcount(n) == 1 && __builtin_clz(n) & 1;
    }
};
