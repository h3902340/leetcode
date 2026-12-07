using namespace std;


class Solution {
   public:
    char findKthBit(int n, int k) {
        return '0' ^ (((k & -k) & ((k >> 1) ^ 1)) == 0);
    }
};
