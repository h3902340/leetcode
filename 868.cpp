using namespace std;


class Solution {
   public:
    int binaryGap(int n) {
        int res = 0;
        int l = -1;
        while (n > 0) {
            if (n & 1) {
                if (l > 0) {
                    res = max(res, l);
                }
                l = 1;
            } else {
                if (l != -1) {
                    l++;
                }
            }
            n >>= 1;
        }
        return res;
    }
};
