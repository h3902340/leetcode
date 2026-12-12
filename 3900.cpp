using namespace std;


const int N = 1e5;
int a[N * 2 + 1][2];
int zero[N + 1];
int one[N + 1];
class Solution {
   public:
    int longestBalanced(string s) {
        int n = s.size();
        int cap = n * 2 + 1;
        for (int i = 0; i < cap; i++) {
            for (int j = 0; j < 2; j++) {
                a[i][j] = -2;
            }
        }
        zero[0] = 0;
        one[0] = 0;
        for (int i = 0; i < n; i++) {
            zero[i + 1] = zero[i];
            one[i + 1] = one[i];
            if (s[i] == '0') {
                zero[i + 1]++;
            } else {
                one[i + 1]++;
            }
        }
        a[n][0] = -1;
        int d = n;
        int res = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                d--;
            } else {
                d++;
            }
            if (a[d][0] != -2) {
                res = max(res, i - a[d][0]);
            }
            if (d + 2 < cap) {
                if (a[d + 2][0] != -2) {
                    if (one[n] > one[i + 1] - one[a[d + 2][0] + 1]) {
                        res = max(res, i - a[d + 2][0]);
                    }
                }
                if (a[d + 2][1] != -2) {
                    res = max(res, i - a[d + 2][1]);
                }
            }
            if (d - 2 >= 0) {
                if (a[d - 2][0] != -2) {
                    if (zero[n] > zero[i + 1] - zero[a[d - 2][0] + 1]) {
                        res = max(res, i - a[d - 2][0]);
                    }
                }
                if (a[d - 2][1] != -2) {
                    res = max(res, i - a[d - 2][1]);
                }
            }
            if (a[d][0] == -2) {
                a[d][0] = i;
            } else if (a[d][1] == -2) {
                a[d][1] = i;
            }
        }
        return res;
    }
};
