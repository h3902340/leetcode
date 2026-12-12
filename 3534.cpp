#include <vector>


using namespace std;


struct Data {
    int i;
    int v;
};
const int N = 1e5;
const int LGN = 17;
int dp[N][LGN];
Data temp[N];
int labelToIndex[N];

class Solution {
   public:
    vector<int> pathExistenceQueries(int n, vector<int>& nums, int maxDiff,
                                     vector<vector<int>>& queries) {
        int m = queries.size();
        int lgn = log2(n) + 1;
        for (int i = 0; i < n; i++) {
            temp[i].i = i;
            temp[i].v = nums[i];
        }
        auto cmp = [](Data a, Data b) { return a.v < b.v; };
        sort(begin(temp), begin(temp) + n, cmp);
        int j = 1;
        for (int i = 0; i < n; i++) {
            Data a = temp[i];
            labelToIndex[a.i] = i;
            if (j < i + 1) {
                j = i + 1;
            }
            while (j < n) {
                Data b = temp[j];
                if (b.v - a.v > maxDiff) {
                    break;
                }
                j++;
            }
            dp[i][0] = j - 1;
        }
        for (int j = 1; j < lgn; j++) {
            for (int i = 0; i < n; i++) {
                int a = dp[i][j - 1];
                dp[i][j] = dp[a][j - 1];
            }
        }
        vector<int> res(m);
        for (int i = 0; i < m; i++) {
            int a = labelToIndex[queries[i][0]];
            int b = labelToIndex[queries[i][1]];
            if (a == b) {
                res[i] = 0;
                continue;
            }
            if (a > b) {
                swap(a, b);
            }
            if (dp[a][0] >= b) {
                res[i] = 1;
                continue;
            }
            res[i] = 0;
            while (a < b) {
                int l = 0;
                int r = lgn - 1;
                int max = -1;
                while (l <= r) {
                    int mid = (l + r) >> 1;
                    if (dp[a][mid] < b) {
                        l = mid + 1;
                        max = mid;
                    } else {
                        r = mid - 1;
                    }
                }
                if (max == -1) {
                    res[i]++;
                    break;
                }
                if (a == dp[a][max]) {
                    res[i] = -1;
                    break;
                }
                a = dp[a][max];
                res[i] += (1 << max);
            }
        }
        return res;
    }
};
