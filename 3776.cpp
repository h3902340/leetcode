using namespace std;


#define ll long long
class Solution {
   public:
    long long minMoves(vector<int>& balance) {
        int n = balance.size();
        int j = -1;
        ll total = 0;
        for (int i = 0; i < n; i++) {
            if (balance[i] < 0) {
                j = i;
            }
            total += balance[i];
        }
        if (total < 0) {
            return -1;
        }
        if (j == -1) {
            return 0;
        }
        int d = 1;
        int a = -balance[j];
        ll res = 0;
        while (a > 0) {
            int l = (j - d) % n;
            if (l < 0) {
                l += n;
            }
            int r = (j + d) % n;
            int b = balance[l] + balance[r];
            if (b < a) {
                res += (ll)b * d;
                a -= b;
                d++;
            } else {
                res += (ll)a * d;
                break;
            }
        }
        return res;
    }
};
