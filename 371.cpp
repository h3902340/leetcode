#include <vector>


using namespace std;


struct Out {
    bool carryOut;
    bool res;
};
class Solution {
   public:
    int getSum(int a, int b) {
        bool c = 0;
        int res = 0;
        int mask = 1;
        while (mask != 0) {
            Out out = adder(a & mask, b & mask, c);
            c = out.carryOut;
            if (out.res) {
                res = res | mask;
            }
            mask <<= 1;
        }
        return res;
    }
    Out adder(bool a, bool b, bool c) {
        Out out;
        out.carryOut = (a & b) | (a & c) | (b & c);
        out.res = a ^ b ^ c;
        return out;
    }
};
