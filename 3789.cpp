using namespace std;


#define ll long long
class Solution {
   public:
    long long minimumCost(int cost1, int cost2, int costBoth, int need1,
                          int need2) {
        ll res = 0;
        if (costBoth < cost1 + cost2) {
            if (need1 < need2) {
                res = (ll)need1 * costBoth;
                if (costBoth < cost2) {
                    res += (ll)(need2 - need1) * costBoth;
                } else {
                    res += (ll)(need2 - need1) * cost2;
                }
            } else {
                res = (ll)need2 * costBoth;
                if (costBoth < cost1) {
                    res += (ll)(need1 - need2) * costBoth;
                } else {
                    res += (ll)(need1 - need2) * cost1;
                }
            }
        } else {
            res = (ll)need1 * cost1 + (ll)need2 * cost2;
        }
        return res;
    }
};
