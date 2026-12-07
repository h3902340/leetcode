using namespace std;


#define ll long long
class Solution {
   public:
    string fractionToDecimal(int numerator, int denominator) {
        ll a = numerator;
        ll b = denominator;
        bool sign = false;
        if (a < 0 && b > 0) {
            a = -a;
            sign = true;
        } else if (a > 0 && b < 0) {
            b = -b;
            sign = true;
        }
        ll q = a / b;
        ll r = a % b;
        string res = (sign ? "-" : "") + to_string(q);
        if (r != 0) {
            res += '.';
            unordered_map<ll, int> appear;
            appear[r] = res.size();
            while (r != 0) {
                r *= 10;
                q = r / b;
                r = r % b;
                res += (q + '0');
                if (r == 0) {
                    break;
                }
                if (appear.count(r)) {
                    res.insert(appear[r], "(");
                    res += ")";
                    break;
                }
                appear[r] = res.size();
            }
        }
        return res;
    }
};
