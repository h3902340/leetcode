using namespace std;


#define ll long long
class Solution {
   public:
    int makeTheIntegerZero(ll num1, int num2) {
        int i = 0;
        while (num1 >= 0) {
            if (__builtin_popcountll(num1) <= i && i <= num1) {
                return i;
            }
            num1 -= num2;
            i++;
        }
        return -1;
    }
};
