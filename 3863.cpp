using namespace std;


class Solution {
   public:
    int minOperations(string s) {
        int n = s.size();
        bool isSorted = true;
        char mn = s[0];
        char mx = s[0];
        int mnc = 1;
        int mxc = 1;
        for (int i = 1; i < n; i++) {
            if (s[i] < s[i - 1]) {
                isSorted = false;
            }
            if (mn > s[i]) {
                mn = s[i];
                mnc = 1;
            } else if (mn == s[i]) {
                mnc++;
            }
            if (mx < s[i]) {
                mx = s[i];
                mxc = 1;
            } else if (mx == s[i]) {
                mxc++;
            }
        }
        if (isSorted) {
            return 0;
        }
        if (n == 2) {
            return -1;
        }
        if (s[0] == mn || s[n - 1] == mx) {
            return 1;
        }
        if (s[0] == mx && s[n - 1] == mn && mxc == 1 && mnc == 1) {
            return 3;
        }
        return 2;
    }
};
