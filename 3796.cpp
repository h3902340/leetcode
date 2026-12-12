using namespace std;


const int N = 1e5;
int a[N];
class Solution {
   public:
    int findMaxVal(int n, vector<vector<int>>& restrictions,
                   vector<int>& diff) {
        for (int i = 0; i < n; i++) {
            a[i] = 0;
        }
        int res = 0;
        for (auto& r : restrictions) {
            int idx = r[0];
            int maxVal = r[1];
            a[idx] = maxVal;
        }
        for (int i = 1; i < n; i++) {
            int v = a[i - 1] + diff[i - 1];
            if (a[i] == 0) {
                a[i] = v;
            } else {
                a[i] = min(a[i], v);
            }
        }
        for (int i = n - 1; i >= 1; i--) {
            if (a[i - 1] - a[i] > diff[i - 1]) {
                a[i - 1] = a[i] + diff[i - 1];
            }
            res = max(res, a[i]);
        }
        return res;
    }
};
