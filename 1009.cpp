using namespace std;


class Solution {
   public:
    int bitwiseComplement(int n) {
        return ((1 << (32 - __builtin_clz(n | 1))) - 1) ^ n;
    }
};
