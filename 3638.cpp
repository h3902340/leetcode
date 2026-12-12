using namespace std;


class Solution {
   public:
    int maxBalancedShipments(vector<int>& weight) {
        int n = weight.size();
        int res = 0;
        int peak = weight[0];
        for (int i = 1; i < n; i++) {
            peak = max(peak, weight[i]);
            if (peak > weight[i]) {
                res++;
                i++;
                if (i == n) {
                    break;
                }
                peak = weight[i];
            }
        }
        return res;
    }
};
