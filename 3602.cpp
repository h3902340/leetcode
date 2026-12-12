using namespace std;


class Solution {
   public:
    string concatHex36(int n) {
        int n2 = n * n;
        int n3 = n2 * n;
        string res = "";
        while (n2 > 0) {
            int r = n2 % 16;
            res += intToBase(r);
            n2 /= 16;
        }
        reverse(res.begin(), res.end());
        string a = "";
        while (n3 > 0) {
            int r = n3 % 36;
            a += intToBase(r);
            n3 /= 36;
        }
        reverse(a.begin(), a.end());
        res += a;
        return res;
    }
    char intToBase(int r) {
        if (r < 10) {
            return r + '0';
        }
        return r - 10 + 'A';
    }
};
