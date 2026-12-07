#include <vector>


using namespace std;


class Solution {
   public:
    int timeRequiredToBuy(vector<int>& tickets, int k) {
        int n = tickets.size();
        int res = k + tickets[k];
        if (tickets[k] == 1) return res;
        for (int i = 0; i < k; i++) {
            tickets[i]--;
        }
        tickets[k]--;
        for (int i = 0; i < n; i++) {
            if (i == k) continue;
            if (tickets[i] > tickets[k]) {
                res += tickets[k];
            } else {
                res += tickets[i];
            }
        }
        return res;
    }
};
