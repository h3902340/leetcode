using namespace std;


#define ll long long
const int C = 26;
ll val[C];
class Solution {
   public:
    long long minCost(string s, vector<int>& cost) {
        int n = s.size();
        ll tot = 0;
        for (int i = 0; i < C; i++) {
            val[i] = 0;
        }
        for (int i = 0; i < n; i++) {
            val[s[i] - 'a'] += cost[i];
            tot += cost[i];
        }
        ll res = 0;
        for (int i = 0; i < C; i++) {
            if (res < val[i]) {
                res = val[i];
            }
        }
        return tot - res;
    }
};
