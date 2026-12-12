#include <vector>


using namespace std;


class Solution {
   public:
    vector<int> minCosts(vector<int> &cost) {
        int n = cost.size();
        int min = cost[0];
        for (int i = 1; i < n; i++) {
            if (cost[i] > min) {
                cost[i] = min;
            } else {
                min = cost[i];
            }
        }
        return cost;
    }
};
