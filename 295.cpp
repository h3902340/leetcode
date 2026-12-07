#include <set>
#include <vector>


using namespace std;


const int NUMMAX = 1e5;

class MedianFinder {
   public:
    priority_queue<int> l;
    priority_queue<int, vector<int>, greater<int>> r;
    double med;
    int cnt;
    MedianFinder() {
        med = NUMMAX + 1;
        cnt = 0;
    }

    void addNum(int num) {
        if (med == NUMMAX + 1) {
            r.push(num);
        } else {
            if (num < med) {
                l.push(num);
            } else {
                r.push(num);
            }
            if (l.size() > r.size()) {
                auto v = l.top();
                l.pop();
                r.push(v);
            } else if (l.size() + 1 < r.size()) {
                auto v = r.top();
                r.pop();
                l.push(v);
            }
        }
        cnt++;
        med = r.top();
        if ((cnt & 1) == 0) {
            med = (l.top() + med) / 2;
        }
    }

    double findMedian() { return med; }
};
