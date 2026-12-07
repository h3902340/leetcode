using namespace std;


#define ll long long
int fmax(int a, int b) { return a > b ? a : b; }
int fmin(int a, int b) { return a > b ? b : a; }
int f(int x1, int x2, int x3, int x4) {
    return x4 - x3 - fmax(x2, x4) + fmin(x1, x3);
}
class Solution {
   public:
    long long largestSquareArea(vector<vector<int>>& bottomLeft,
                                vector<vector<int>>& topRight) {
        int n = bottomLeft.size();
        int mx = 0;
        for (int i = 0; i < n; i++) {
            int a = topRight[i][0] - bottomLeft[i][0];
            int b = topRight[i][1] - bottomLeft[i][1];
            for (int j = i + 1; j < n; j++) {
                int w = a + f(bottomLeft[i][0], topRight[i][0],
                              bottomLeft[j][0], topRight[j][0]);
                if (w <= mx) {
                    continue;
                }
                int h = b + f(bottomLeft[i][1], topRight[i][1],
                              bottomLeft[j][1], topRight[j][1]);
                if (h <= mx) {
                    continue;
                }
                mx = fmin(w, h);
            }
        }
        return (ll)mx * mx;
    }
};
