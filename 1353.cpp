#include <vector>


using namespace std;


class Solution {
   public:
    int maxEvents(vector<vector<int>>& events) {
        int n = events.size();
        auto cmp = [](vector<int>& a, vector<int>& b) { return a[0] < b[0]; };
        sort(events.begin(), events.end(), cmp);
        priority_queue<int, vector<int>, greater<int>> pq;
        int res = 0;
        int i = 0;
        int d = 1;
        while (i < n) {
            while (i < n && events[i][0] == d) {
                pq.push(events[i][1]);
                i++;
            }
            if (!pq.empty()) {
                pq.pop();
                res++;
            }
            if (i < n && pq.empty()) {
                d = events[i][0];
            } else {
                d++;
            }
            while (!pq.empty() && pq.top() < d) {
                pq.pop();
            }
        }
        while (true) {
            while (!pq.empty() && pq.top() < d) {
                pq.pop();
            }
            if (pq.empty()) break;
            pq.pop();
            res++;
            d++;
        }
        return res;
    }
};
