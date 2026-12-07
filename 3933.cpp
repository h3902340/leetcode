#include "Jutil.h"
using namespace std;

#define KNRM "\x1B[0m"
#define KRED "\x1B[31m"
#define KGRN "\x1B[32m"

#define lg2(n) (31 - __builtin_clz(n))
const int N = 200;
const int M = 200;
const int LGN = lg2(N) + 1;
const int LGM = lg2(M) + 1;
class RMQ2 {
    int rmq[N][LGN][M][LGM];

   public:
    void init(vector<vector<int>>& arr, int n, int m) {
        int lgn = lg2(n);
        int lgm = lg2(m);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                rmq[i][0][j][0] = arr[i][j];
            }
            int k = 1;
            for (int l = 1; l <= lgm; l++) {
                int cap = m - (k << 1) + 1;
                for (int j = 0; j < cap; j++) {
                    rmq[i][0][j][l] =
                        max(rmq[i][0][j][l - 1], rmq[i][0][j + k][l - 1]);
                }
                k <<= 1;
            }
        }
        for (int j = 0; j < m; j++) {
            int k = 1;
            for (int l = 1; l <= lgn; l++) {
                int cap = n - (k << 1) + 1;
                for (int i = 0; i < cap; i++) {
                    rmq[i][l][j][0] =
                        max(rmq[i][l - 1][j][0], rmq[i + k][l - 1][j][0]);
                }
                k <<= 1;
            }
        }
        for (int i = 0; i < n; i++) {
            int k = 1;
            for (int l = 1; l <= lgn; l++) {
                for (int j = 0; j < m; j++) {
                    int k2 = 1;
                    for (int l2 = 1; l2 <= lgm; l2++) {
                        rmq[i][l][j][l2] = findMax(i, j, i + k, j + k2);
                        printf("rmq[%d][%d][%d][%d]:%d\n", i, l, j, l2,
                               rmq[i][l][j][l2]);
                        k2 <<= 1;
                    }
                }
                k <<= 1;
            }
        }
    }
    int findMax(int i, int j, int i2, int j2) {
        int k = lg2(i2 - i + 1);
        int k2 = lg2(j2 - j + 1);
        return max({rmq[i][k][j][k2], rmq[i][k][j2 - (1 << k2) + 1][k2],
                    rmq[i2 - (1 << k) + 1][k][j][k2],
                    rmq[i2 - (1 << k) + 1][k][j2 - (1 << k2) + 1][k2]});
    }
};
RMQ2 rmq;
class Solution {
   public:
    int countLocalMaximums(vector<vector<int>>& matrix) {
        int n = matrix.size();
        int m = matrix[0].size();
        rmq.init(matrix, n, m);
        int res = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                int x = matrix[i][j];
                if (x == 0) {
                    continue;
                }
                bool ok = true;
                if (i - x >= 0) {
                    if (rmq.findMax(i - x, max(0, j - x + 1), i - x,
                                    min(m - 1, j + x - 1)) > x) {
                        ok = false;
                    }
                }
                if (ok && i + x < n) {
                    if (rmq.findMax(i + x, max(0, j - x + 1), i + x,
                                    min(m - 1, j + x - 1)) > x) {
                        ok = false;
                    }
                }
                if (ok) {
                    if (rmq.findMax(max(0, i - x + 1), max(0, j - x),
                                    min(n - 1, i + x - 1),
                                    min(m - 1, j + x)) > x) {
                        ok = false;
                    }
                    if (i == 1 && j == 5)
                        printf("i:%d,j:%d,findMax:%d\n", i, j,
                               rmq.findMax(max(0, i - x + 1), max(0, j - x),
                                           min(n - 1, i + x - 1),
                                           min(m - 1, j + x)));
                }
                if (ok) {
                    res++;
                    printf("i:%d,j:%d,x:%d\n", i, j, x);
                }
            }
        }
        return res;
    }
};

int main() {
    string problemName = "3933";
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
        auto matrix = jread_vector2d(line_in);
        auto res = sol.countLocalMaximums(matrix);
        getline(file_out, line_out);
        auto ans = jread_int(line_out);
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