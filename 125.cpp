#include <vector>


using namespace std;


class Solution {
   public:
    bool isPalindrome(string s) {
        int i = 0;
        int j = s.size() - 1;
        bool res = true;
        while (i <= j) {
            while (i <= j && !isAlphanumeric(s[i])) {
                i++;
            }
            if (i > j) break;
            while (i <= j && !isAlphanumeric(s[j])) {
                j--;
            }
            if (s[i] != s[j]) {
                res = false;
                break;
            }
            i++;
            j--;
        }
        return res;
    }
    bool isAlphanumeric(char &c) {
        if (c >= '0' && c <= '9') return true;
        if (c >= 'a' && c <= 'z') return true;
        if (c >= 'A' && c <= 'Z') {
            c = c - 'A' + 'a';
            return true;
        }
        return false;
    }
};
