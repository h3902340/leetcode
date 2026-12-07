#include <vector>


using namespace std;


class Solution {
   public:
    int fillCups(vector<int>& amount) {
        priority_queue<int> pq;
        for (auto e : amount) {
            if (e > 0) {
                pq.push(e);
            }
        }
        int res = 0;
        while (!pq.empty()) {
            int t = pq.top();
            pq.pop();
            if (!pq.empty()) {
                int t2 = pq.top();
                pq.pop();
                t2--;
                if (t2 > 0) {
                    pq.push(t2);
                }
            }
            t--;
            if (t > 0) {
                pq.push(t);
            }
            res++;
        }
        return res;
    }
};
