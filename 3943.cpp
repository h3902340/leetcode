#include "Jutil.h"
using namespace std;

#define KNRM "\x1B[0m"
#define KRED "\x1B[31m"
#define KGRN "\x1B[32m"

#define ll long long
class Solution {
   public:
    vector<int> numberOfPairs(vector<int>& nums1, vector<int>& nums2,
                              vector<vector<int>>& queries) {
        int m = nums1.size();
        int n = nums2.size();
        int q = queries.size();
        int k = sqrt(n);
        int cap = (n - 1) / k + 1;
        vector<ll> arr(n);
        vector<unordered_map<ll, int>> b(cap);
        vector<ll> d(cap);
        vector<int> res;
        for (int i = 0; i < n; i++) {
            b[i / k][nums2[i]]++;
            arr[i] = nums2[i];
        }
        for (int i = 0; i < q; i++) {
            if (queries[i][0] == 1) {
                int x = queries[i][1];
                int y = queries[i][2];
                int val = queries[i][3];
                int l = x / k;
                int r = y / k;
                if (l == r) {
                    for (int j = x; j <= y; j++) {
                        arr[j] += val;
                    }
                    b[l].clear();
                    for (int j = l * k; j < min((l + 1) * k, n); j++) {
                        arr[j] += d[l];
                        b[l][arr[j]]++;
                    }
                    d[l] = 0;
                    continue;
                }
                for (int j = (l + 1) * k - 1; j >= x; j--) {
                    arr[j] += val;
                }
                b[l].clear();
                for (int j = (l + 1) * k - 1; j >= l * k; j--) {
                    arr[j] += d[l];
                    b[l][arr[j]]++;
                }
                d[l] = 0;
                for (int j = r * k; j <= y; j++) {
                    arr[j] += val;
                }
                b[r].clear();
                for (int j = r * k; j < min((r + 1) * k, n); j++) {
                    arr[j] += d[r];
                    b[r][arr[j]]++;
                }
                d[r] = 0;
                for (int j = (l + 1); j < r; j++) {
                    d[j] += val;
                }
                continue;
            }
            int tot = queries[i][1];
            int c = 0;
            for (auto e : nums1) {
                int tar = tot - e;
                for (int j = 0; j < cap; j++) {
                    c += b[j][tar - d[j]];
                }
            }
            res.push_back(c);
        }
        return res;
    }
};

int main() {
    string problemName = "3943";
    auto begin = jtimer();
    Solution sol;
    ifstream file_in("testcases/" + problemName + "_in.txt");
    ifstream file_out("testcases/" + problemName + "_out.txt");
    bool allPass = true;
    int caseCount = 0;
    int passCount = 0;
    string line_in;
    string line_out;
    while (getline(file_in, line_in)) {
        auto nums1 = jread_vector(line_in);
        getline(file_in, line_in);
        auto nums2 = jread_vector(line_in);
        getline(file_in, line_in);
        auto queries = jread_vector2d(line_in);
        auto res = sol.numberOfPairs(nums1, nums2, queries);
        getline(file_out, line_out);
        auto ans = jread_vector(line_out);
        printf("Case %d", ++caseCount);
        if (res == ans) {
            passCount++;
            printf(" %s(PASS)", KGRN);
        } else {
            printf(" %s(WRONG)", KRED);
            allPass = false;
        }
        printf("\n%s", KNRM);
        jprint(res, "res");
        jprint(ans, "ans");
        printf("\n");
    }
    if (allPass) {
        printf("%sALL CORRECT [%d/%d]\n%s", KGRN, passCount, caseCount, KNRM);
    } else {
        printf("%sWRONG ANSWER [%d/%d]\n%s", KRED, passCount, caseCount, KNRM);
    }
    auto end = jtimer();
    jprint_time(begin, end);
    return 0;
}