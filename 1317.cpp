using namespace std;


vector<int> res(2);
class Solution {
   public:
    vector<int> getNoZeroIntegers(int n) {
        res[0] = 0;
        res[1] = 0;
        int m = 1;
        while (n > 1) {
            int r = n % 10;
            if (r < 2) {
                res[0] += (5 + r) * m;
                res[1] += 5 * m;
                n -= 10;
            } else {
                res[0] += m;
                res[1] += (r - 1) * m;
            }
            n /= 10;
            m *= 10;
        }
        if (n != 0) {
            res[0] += m;
        }
        return res;
    }
};
