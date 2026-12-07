#include <vector>


using namespace std;


#define ll long long
const int N = 5e4;
int q[N];
class Solution {
   public:
    int maximumRobots(vector<int>& chargeTimes, vector<int>& runningCosts,
                      long long budget) {
        int n = chargeTimes.size();
        int i = 0;
        ll c = 0;
        int l = 0;
        int r = -1;
        ll sum = 0;
        for (int j = 0; j < n; j++) {
            while (r >= l && q[r] < chargeTimes[j]) {
                r--;
            }
            q[++r] = chargeTimes[j];
            sum += runningCosts[j];
            c = q[l] + sum * (j - i + 1);
            if (c > budget) {
                if (chargeTimes[i] == q[l]) {
                    l++;
                }
                sum -= runningCosts[i];
                i++;
            }
        }
        return n - i;
    }
};
