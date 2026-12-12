using namespace std;


#define ll long long
class Solution {
public:
    long long maxProfit(vector<int>& prices, vector<int>& strategy, int k) {
        int n = prices.size();
        ll res = 0;
        for (int i = 0; i < k; i++) {
            strategy[i] *= prices[i];
            res += strategy[i];
        }
        ll a = 0;
        for (int i = k; i < n; i++) {
            strategy[i] *= prices[i];
            a += strategy[i];
        }
        res += a;
        int half = k >> 1;
        for (int i = half; i < k; i++) {
            a += prices[i];
        }
        int cap = n - k;
        for (int i = 0; i < cap; i++) {
            if (res < a) {
                res = a;
            }
            a += strategy[i] - strategy[i + k] + prices[i + k] -
                 prices[i + half];
        }
        if (res < a) {
            res = a;
        }
        return res;
    }
};
