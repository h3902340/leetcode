using namespace std;


class Solution {
   public:
    int intersectionSizeTwo(vector<vector<int>>& intervals) {
        int n = intervals.size();
        auto cmp = [](vector<int>& a, vector<int>& b) {
            if (a[1] == b[1]) {
                return a[0] > b[0];
            }
            return a[1] < b[1];
        };
        sort(begin(intervals), end(intervals), cmp);
        int res = 2;
        int s = intervals[0][1] - 1;
        int t = intervals[0][1];
        for (int i = 1; i < n; i++) {
            int l = intervals[i][0];
            int r = intervals[i][1];
            if (l <= s) {
                continue;
            }
            if (l > t) {
                res += 2;
                s = r - 1;
                t = r;
            } else {
                res++;
                s = t;
                t = r;
            }
        }
        return res;
    }
};
