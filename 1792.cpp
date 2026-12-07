using namespace std;


struct Frac {
    int x;
    int y;
    double delta;
};

class Solution {
   public:
    double maxAverageRatio(vector<vector<int>>& classes, int extraStudents) {
        int n = classes.size();
        double res = 0;
        auto cmp = [](Frac& a, Frac& b) { return a.delta < b.delta; };
        priority_queue<Frac, vector<Frac>, decltype(cmp)> pq(cmp);
        for (auto& c : classes) {
            pq.push({c[0], c[1], calcDelta(c[0], c[1])});
            res += (double)c[0] / c[1];
        }
        for (int i = 0; i < extraStudents; i++) {
            Frac t = pq.top();
            pq.pop();
            res += t.delta;
            t.x++;
            t.y++;
            t.delta = calcDelta(t.x, t.y);
            pq.push(t);
        }
        res /= n;
        return res;
    }
    double calcDelta(int x, int y) {
        return (double)(x + 1) / (y + 1) - (double)x / y;
    }
};
