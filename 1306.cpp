#include "Jutil.h"
using namespace std;

#define KNRM "\x1B[0m"
#define KRED "\x1B[31m"
#define KGRN "\x1B[32m"

const int N = 5e4;
int q[N];
bool vis[N];
class Solution {
   public:
    bool canReach(vector<int>& arr, int start) {
        if (arr[start] == 0) {
            return true;
        }
        int n = arr.size();
        for (int i = 0; i < n; i++) {
            vis[i] = 0;
        }
        int l = 0;
        int r = 1;
        q[0] = start;
        vis[start] = 1;
        while (l < r) {
            int u = q[l++];
            int x = u - arr[u];
            int y = u + arr[u];
            if (x >= 0) {
                if (arr[x] == 0) {
                    return true;
                }
                if (!vis[x]) {
                    q[r++] = x;
                    vis[x] = 1;
                }
            }
            if (y < n) {
                if (arr[y] == 0) {
                    return true;
                }
                if (!vis[y]) {
                    q[r++] = y;
                    vis[y] = 1;
                }
            }
        }
        return false;
    }
};

int main() {
    string problemName = "1306";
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
        auto arr = jread_vector(line_in);
        getline(file_in, line_in);
        auto start = jread_int(line_in);
        auto res = sol.canReach(arr, start);
        getline(file_out, line_out);
        auto ans = jread_bool(line_out);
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