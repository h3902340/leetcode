using namespace std;


class Solution {
   public:
    int minOperations(string s, int k) {
        int n = s.size();
        int a = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] == '0') {
                a++;
            }
        }
        if (a == 0) {
            return 0;
        }
        if (k == n) {
            if (a == n) {
                return 1;
            }
            return -1;
        }
        int q = a / k;
        if (a % k == 0) {
            return q;
        }
        q++;
        int x = (n - a + n - k - 1) / (n - k);
        if (x % 2 == 0) {
            x++;
        }
        if (x < q) {
            if (q % 2 == 0) {
                x = q + 1;
            } else {
                x = q;
            }
        }
        int y = (a + n - k - 1) / (n - k);
        if (y % 2 == 1) {
            y++;
        }
        if (y < q) {
            if (q % 2 == 0) {
                y = q;
            } else {
                y = q + 1;
            }
        }
        if ((q * k - a) % 2 == 1) {
            if (k % 2 == 0) {
                return -1;
            }
            q++;
            if (q % 2 == 0) {
                return y;
            } else {
                return x;
            }
        }
        if (k % 2 == 0) {
            return min(x, y);
        }
        if (q % 2 == 0) {
            return y;
        }
        return x;
    }
};
