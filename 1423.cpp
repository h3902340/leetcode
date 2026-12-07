#include <vector>


using namespace std;


class Solution {
   public:
    int maxScore(vector<int>& cardPoints, int k) {
        int n = cardPoints.size();
        int res = 0;
        for (int i = 0; i < k; i++) {
            res += cardPoints[i];
        }
        int a = res;
        for (int i = k - 1; i >= 0; i--) {
            a = a - cardPoints[i] + cardPoints[n - k + i];
            if (res < a) {
                res = a;
            }
        }
        return res;
    }
};
