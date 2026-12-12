using namespace std;


class Solution {
   public:
    bool validDigit(int n, int x) {
        bool one = false;
        int d = 0;
        while (n > 0) {
            d = n % 10;
            if (d == x) {
                one = true;
            }
            n /= 10;
        }
        if (x != 0 && d == x) {
            return false;
        }
        return one;
    }
};
