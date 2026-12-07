#include <vector>


using namespace std;


const int D = 10;
int digits[D];

class Solution {
   public:
    bool isPalindrome(int x) {
        if (x < 0) return false;
        int d = 0;
        while (x > 0) {
            digits[d++] = x % 10;
            x /= 10;
        }
        int i = 0;
        int j = d - 1;
        while (i <= j) {
            if (digits[i] != digits[j]) return false;
            i++;
            j--;
        }
        return true;
    }
};
