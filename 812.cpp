using namespace std;


class Solution {
   public:
    double largestTriangleArea(vector<vector<int>>& p) {
        int n = p.size();
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                for (int k = j + 1; k < n; k++) {
                    int a = abs(p[i][0] * (p[j][1] - p[k][1]) +
                                p[j][0] * (p[k][1] - p[i][1]) +
                                p[k][0] * (p[i][1] - p[j][1]));
                    if (res < a) {
                        res = a;
                    }
                }
            }
        }
        if (res & 1) {
            return .5 + ((res - 1) >> 1);
        }
        return res >> 1;
    }
};
