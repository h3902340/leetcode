using namespace std;


class Solution {
   public:
    bool hasAlternatingBits(int n) {
        return __builtin_popcount(n ^ (n >> 2)) == 1;
    }
};
