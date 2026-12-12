using namespace std;


#define ll long long
class Solution {
   public:
    long long minimumCost(string s, string t, int flipCost, int swapCost,
                          int crossCost) {
        int n = s.size();
        int a = 0;
        int b = 0;
        for (int i = 0; i < n; i++) {
            if (s[i] != t[i]) {
                a++;
                if (s[i] == '1') {
                    b++;
                } else {
                    b--;
                }
            }
        }
        if (b < 0) {
            b = -b;
        }
        a -= b;
        swapCost = min(swapCost, flipCost << 1);
        crossCost = min(crossCost + swapCost, flipCost << 1);
        b += (a & 1);
        ll res = (ll)(a >> 1) * swapCost + (ll)(b >> 1) * crossCost;
        if (b & 1) {
            res += flipCost;
        }
        return res;
    }
};
