#include "Jutil.h"
using namespace std;

#define KNRM "\x1B[0m"
#define KRED "\x1B[31m"
#define KGRN "\x1B[32m"

class Solution {
   public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        int m = arr1.size();
        int n = arr2.size();
        unordered_set<int> se;
        for (int i = 0; i < m; i++) {
            int d = arr1[i];
            while (d > 0) {
                se.insert(d);
                d /= 10;
            }
        }
        int res = 0;
        for (int i = 0; i < n; i++) {
            int d = arr2[i];
            while (d > 0 && !se.count(d)) {
                d /= 10;
            }
            int a = 0;
            while (d > 0) {
                d /= 10;
                a++;
            }
            res = max(res, a);
        }
        return res;
    }
};

int main() {
    string problemName = "3043";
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
        auto arr1 = jread_vector(line_in);
        getline(file_in, line_in);
        auto arr2 = jread_vector(line_in);
        auto res = sol.longestCommonPrefix(arr1, arr2);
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