#include <vector>


using namespace std;


const int N = 100;
vector<int> way(N + 1);
class Solution {
   public:
    vector<int> findCoins(vector<int>& numWays) {
        int n = numWays.size();
        for (int i = 1; i <= n; i++) {
            way[i] = 0;
        }
        way[0] = 1;
        vector<int> res;
        for (int i = 0; i < n; i++) {
            int coin = i + 1;
            if (numWays[i] == way[coin]) {
                continue;
            }
            if (numWays[i] < way[coin]) {
                return {};
            }
            if (numWays[i] > way[coin] + 1) {
                return {};
            }
            res.push_back(coin);
            for (int j = coin; j <= n; j++) {
                way[j] += way[j - coin];
            }
        }
        return res;
    }
};
