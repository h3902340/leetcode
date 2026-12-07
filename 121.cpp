#include <vector>


using namespace std;


class Solution {
   public:
    int maxProfit(vector<int>& prices) {
        int n = prices.size();
        int res = 0;
        int min = prices[0];
        int max = prices[0];
        for (int i = 1; i < n; i++) {
            if (min > prices[i]) {
                if (res < max - min) {
                    res = max - min;
                }
                min = prices[i];
                max = prices[i];
            } else if (max < prices[i]) {
                max = prices[i];
            }
        }
        if (res < max - min) {
            res = max - min;
        }
        return res;
    }
};
