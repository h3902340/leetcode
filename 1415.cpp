using namespace std;


class Solution {
   public:
    string getHappyString(int n, int k) {
        string res(n, 'a');
        int q = (k - 1) >> (n - 1);
        if (q > 2) {
            return "";
        }
        res[0] += q;
        k = k - (q << (n - 1)) - 1;
        for (int i = 1; i < n; i++) {
            bool a = (k & (1 << (n - 1 - i))) != 0;
            if (res[i - 1] == 'a') {
                res[i] = res[i - 1] + 1 + a;
            } else if (res[i - 1] == 'b') {
                res[i] = res[i - 1] + (a << 1) - 1;
            } else {
                res[i] = 'a' + a;
            }
        }
        return res;
    }
};
