#include <vector>


using namespace std;


class Solution {
   public:
    int myAtoi(string s) {
        int n = s.size();
        int res = 0;
        bool isNeg = false;
        int start = 0;
        while (start < n && s[start] == ' ') {
            start++;
        }
        for (int i = start; i < n; i++) {
            if (s[i] < '0' || s[i] > '9') {
                if (i == start) {
                    if (s[i] == '-') {
                        isNeg = true;
                    } else if (s[i] == '+') {
                        isNeg = false;
                    } else {
                        break;
                    }
                    continue;
                }
                break;
            }
            if (isNeg) {
                if (INT32_MIN / 10 > res || (INT32_MIN / 10 == res &&
                                             -(INT32_MIN % 10) <= s[i] - '0')) {
                    res = INT32_MIN;
                    break;
                }
                res = res * 10 - (s[i] - '0');
            } else {
                if (INT32_MAX / 10 < res ||
                    (INT32_MAX / 10 == res && INT32_MAX % 10 <= s[i] - '0')) {
                    res = INT32_MAX;
                    break;
                }
                res = res * 10 + (s[i] - '0');
            }
        }
        return res;
    }
};
