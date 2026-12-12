using namespace std;


class Solution {
public:
    int almostPalindromic(string s) {
        int n = s.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            int r = 1;
            while (true) {
                if (i - r >= 0 && i + r < n&&s[i - r] == s[i + r]) {
                    r++;
                } else {
                    int t = r;
                    while (i - t - 1 >= 0 && i + t < n &&
                           s[i - t - 1] == s[i + t]) {
                        t++;
                    }
                    while (i - r >= 0 && i + r + 1 < n &&
                           s[i - r] == s[i + r + 1]) {
                        r++;
                    }
                    r = max(r, t);
                    break;
                }
            }
            int l = r * 2 - 1;
            if (l==n) {
                l--;
            } else {
                l++;
            }
            res = max(res, l);

            r = 0;
            while (true) {
                if (i - r >= 0 && i + 1 + r < n&&s[i - r] == s[i + 1 + r]) {
                    r++;
                } else {
                    int t = r;
                    while (i - t - 1 >= 0 && i + 1 + t < n &&
                           s[i - t - 1] == s[i + 1 + t]) {
                        t++;
                    }
                    while (i - r >= 0 && i + 1 + r + 1 < n &&
                           s[i - r] == s[i + 1 + r + 1]) {
                        r++;
                    }
                    r = max(r, t);
                    break;
                }
            }
            l = r * 2;
            if (l==n) {
                l--;
            } else {
                l++;
            }
            res = max(res, l);
        }
        return res;
    }
};
