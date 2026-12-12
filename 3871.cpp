using namespace std;


#define ll long long
class Solution {
   public:
    long long countCommas(long long n) {
        if (n < 1000) {
            return 0;
        }
        ll res = 0;
        ll a = 1e6;
        int b = 1;
        while (true) {
            if (n < a) {
                res += (n - (a / 1000) + 1) * b;
                break;
            }
            res += (a - (a / 1000)) * b;
            a *= 1000;
            b++;
        }
        return res;
    }
};
