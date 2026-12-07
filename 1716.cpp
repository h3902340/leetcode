using namespace std;


class Solution {
   public:
    int totalMoney(int n) {
        int q = n / 7;
        int r = n % 7;
        return 28 * q + (7 * q * (q - 1) >> 1) + ((q + 1 + q + r) * r >> 1);
    }
};
