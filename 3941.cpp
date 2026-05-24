#include "Jutil.h"
using namespace std;

#define KNRM "\x1B[0m"
#define KRED "\x1B[31m"
#define KGRN "\x1B[32m"

const int U = 256;
bool se[U + 1];
class Solution {
   public:
    int passwordStrength(string password) {
        memset(se, 0, sizeof(se));
        int res = 0;
        for (auto& c : password) {
            if (!se[c]) {
                if ('a' <= c && c <= 'z') {
                    res++;
                }
                if ('A' <= c && c <= 'Z') {
                    res += 2;
                }
                if ('0' <= c && c <= '9') {
                    res += 3;
                }
                if (c == '!' || c == '@' || c == '#' || c == '$') {
                    res += 5;
                }
                se[c] = true;
            }
        }
        return res;
    }
};

int main() {
    string problemName = "3941";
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
        auto password = jread_string(line_in);
        auto res = sol.passwordStrength(password);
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