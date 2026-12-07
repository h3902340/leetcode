using namespace std;


#define ll long long
class Solution {
   public:
    long long getDescentPeriods(vector<int>& prices) {
        int n = prices.size();
        ll res = 1;
        int cnt = 1;
        for (int i = 1; i < n; i++) {
            if (prices[i] + 1 == prices[i - 1]) {
                cnt++;
            } else {
                cnt = 1;
            }
            res += cnt;
        }
        return res;
    }
};
