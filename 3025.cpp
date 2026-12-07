using namespace std;


class Solution {
   public:
    int numberOfPairs(vector<vector<int>>& points) {
        int n = points.size();
        auto cmp = [](vector<int>& a, vector<int>& b) {
            if (a[0] == b[0]) {
                return a[1] > b[1];
            }
            return a[0] < b[0];
        };
        sort(points.begin(), points.end(), cmp);
        int res = 0;
        for (int i = 0; i < n; i++) {
            int y = INT32_MIN;
            for (int j = i + 1; j < n; j++) {
                if (points[i][1] < points[j][1]) {
                    continue;
                }
                if (y < points[j][1]) {
                    y = points[j][1];
                    res++;
                    if (y == points[i][1]) {
                        break;
                    }
                }
            }
        }
        return res;
    }
};
